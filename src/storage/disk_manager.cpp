#include "storage/disk_manager.h"

#include <sys/stat.h>

#include <filesystem>
#include <stdexcept>

#include "glog/logging.h"
#include "page/bitmap_page.h"

DiskManager::DiskManager(const std::string &db_file) : file_name_(db_file) {
  std::scoped_lock<std::recursive_mutex> lock(db_io_latch_);
  db_io_.open(db_file, std::ios::binary | std::ios::in | std::ios::out);
  // directory or file does not exist
  if (!db_io_.is_open()) {
    db_io_.clear();
    // create a new file
    std::filesystem::path p = db_file;
    if (p.has_parent_path()) std::filesystem::create_directories(p.parent_path());
    db_io_.open(db_file, std::ios::binary | std::ios::trunc | std::ios::out);
    db_io_.close();
    // reopen with original mode
    db_io_.open(db_file, std::ios::binary | std::ios::in | std::ios::out);
    if (!db_io_.is_open()) {
      throw std::exception();
    }
  }
  ReadPhysicalPage(META_PAGE_ID, meta_data_);
}

void DiskManager::Close() {
  std::scoped_lock<std::recursive_mutex> lock(db_io_latch_);
  WritePhysicalPage(META_PAGE_ID, meta_data_);
  if (!closed) {
    db_io_.close();
    closed = true;
  }
}

void DiskManager::ReadPage(page_id_t logical_page_id, char *page_data) {
  ASSERT(logical_page_id >= 0, "Invalid page id.");
  ReadPhysicalPage(MapPageId(logical_page_id), page_data);
}

void DiskManager::WritePage(page_id_t logical_page_id, const char *page_data) {
  ASSERT(logical_page_id >= 0, "Invalid page id.");
  WritePhysicalPage(MapPageId(logical_page_id), page_data);
}

/**
 * Physical layout:
 *   | Meta(0) | Bitmap_0 | data...(BITMAP_SIZE pages) | Bitmap_1 | data... | ...
 * Logical page id only counts data pages and is 0-based across all extents.
 */
page_id_t DiskManager::AllocatePage() {
  std::scoped_lock<std::recursive_mutex> lock(db_io_latch_);
  auto *meta_page = reinterpret_cast<DiskFileMetaPage *>(meta_data_);

  // Find first extent that still has free pages, or create a new one
  uint32_t target_extent = meta_page->num_extents_;
  for (uint32_t i = 0; i < meta_page->num_extents_; ++i) {
    if (meta_page->extent_used_page_[i] < BITMAP_SIZE) {
      target_extent = i;
      break;
    }
  }

  if (target_extent == meta_page->num_extents_) {
    // Create new extent. Initialize its bitmap page (all zeros).
    char zero_buf[PAGE_SIZE];
    memset(zero_buf, 0, PAGE_SIZE);
    // Bitmap page physical id for new extent
    page_id_t bitmap_physical = 1 + static_cast<page_id_t>(target_extent) *
                                        (static_cast<page_id_t>(BITMAP_SIZE) + 1);
    WritePhysicalPage(bitmap_physical, zero_buf);
    meta_page->num_extents_++;
    meta_page->extent_used_page_[target_extent] = 0;
  }

  // Read the bitmap, allocate within it, write back.
  page_id_t bitmap_physical = 1 + static_cast<page_id_t>(target_extent) *
                                      (static_cast<page_id_t>(BITMAP_SIZE) + 1);
  char bitmap_buf[PAGE_SIZE];
  ReadPhysicalPage(bitmap_physical, bitmap_buf);
  auto *bitmap = reinterpret_cast<BitmapPage<PAGE_SIZE> *>(bitmap_buf);
  uint32_t page_offset = 0;
  bool ok = bitmap->AllocatePage(page_offset);
  ASSERT(ok, "BitmapPage::AllocatePage failed unexpectedly.");
  WritePhysicalPage(bitmap_physical, bitmap_buf);

  // Update meta book-keeping
  meta_page->num_allocated_pages_++;
  meta_page->extent_used_page_[target_extent]++;

  page_id_t logical_page_id =
      static_cast<page_id_t>(target_extent) * static_cast<page_id_t>(BITMAP_SIZE) +
      static_cast<page_id_t>(page_offset);
  return logical_page_id;
}

void DiskManager::DeAllocatePage(page_id_t logical_page_id) {
  std::scoped_lock<std::recursive_mutex> lock(db_io_latch_);
  if (logical_page_id < 0) return;
  auto *meta_page = reinterpret_cast<DiskFileMetaPage *>(meta_data_);
  uint32_t extent_id = static_cast<uint32_t>(logical_page_id) / BITMAP_SIZE;
  uint32_t page_offset = static_cast<uint32_t>(logical_page_id) % BITMAP_SIZE;
  if (extent_id >= meta_page->num_extents_) return;

  page_id_t bitmap_physical = 1 + static_cast<page_id_t>(extent_id) *
                                      (static_cast<page_id_t>(BITMAP_SIZE) + 1);
  char bitmap_buf[PAGE_SIZE];
  ReadPhysicalPage(bitmap_physical, bitmap_buf);
  auto *bitmap = reinterpret_cast<BitmapPage<PAGE_SIZE> *>(bitmap_buf);
  if (bitmap->DeAllocatePage(page_offset)) {
    WritePhysicalPage(bitmap_physical, bitmap_buf);
    if (meta_page->num_allocated_pages_ > 0) meta_page->num_allocated_pages_--;
    if (meta_page->extent_used_page_[extent_id] > 0)
      meta_page->extent_used_page_[extent_id]--;
  }
}

bool DiskManager::IsPageFree(page_id_t logical_page_id) {
  std::scoped_lock<std::recursive_mutex> lock(db_io_latch_);
  if (logical_page_id < 0) return false;
  auto *meta_page = reinterpret_cast<DiskFileMetaPage *>(meta_data_);
  uint32_t extent_id = static_cast<uint32_t>(logical_page_id) / BITMAP_SIZE;
  uint32_t page_offset = static_cast<uint32_t>(logical_page_id) % BITMAP_SIZE;
  if (extent_id >= meta_page->num_extents_) return true;
  page_id_t bitmap_physical = 1 + static_cast<page_id_t>(extent_id) *
                                      (static_cast<page_id_t>(BITMAP_SIZE) + 1);
  char bitmap_buf[PAGE_SIZE];
  ReadPhysicalPage(bitmap_physical, bitmap_buf);
  auto *bitmap = reinterpret_cast<BitmapPage<PAGE_SIZE> *>(bitmap_buf);
  return bitmap->IsPageFree(page_offset);
}

page_id_t DiskManager::MapPageId(page_id_t logical_page_id) {
  // Skip meta page (1) + bitmap pages for each prior extent + bitmap page of current extent.
  page_id_t extent_id = logical_page_id / static_cast<page_id_t>(BITMAP_SIZE);
  page_id_t offset_in_extent = logical_page_id % static_cast<page_id_t>(BITMAP_SIZE);
  return 1 /* meta */ +
         extent_id * (static_cast<page_id_t>(BITMAP_SIZE) + 1) +
         1 /* current extent's bitmap */ +
         offset_in_extent;
}

int DiskManager::GetFileSize(const std::string &file_name) {
  struct stat stat_buf;
  int rc = stat(file_name.c_str(), &stat_buf);
  return rc == 0 ? stat_buf.st_size : -1;
}

void DiskManager::ReadPhysicalPage(page_id_t physical_page_id, char *page_data) {
  int offset = physical_page_id * PAGE_SIZE;
  // check if read beyond file length
  if (offset >= GetFileSize(file_name_)) {
#ifdef ENABLE_BPM_DEBUG
    LOG(INFO) << "Read less than a page" << std::endl;
#endif
    memset(page_data, 0, PAGE_SIZE);
  } else {
    // set read cursor to offset
    db_io_.seekp(offset);
    db_io_.read(page_data, PAGE_SIZE);
    // if file ends before reading PAGE_SIZE
    int read_count = db_io_.gcount();
    if (read_count < PAGE_SIZE) {
#ifdef ENABLE_BPM_DEBUG
      LOG(INFO) << "Read less than a page" << std::endl;
#endif
      memset(page_data + read_count, 0, PAGE_SIZE - read_count);
    }
  }
}

void DiskManager::WritePhysicalPage(page_id_t physical_page_id, const char *page_data) {
  size_t offset = static_cast<size_t>(physical_page_id) * PAGE_SIZE;
  // set write cursor to offset
  db_io_.seekp(offset);
  db_io_.write(page_data, PAGE_SIZE);
  // check for I/O error
  if (db_io_.bad()) {
    LOG(ERROR) << "I/O error while writing";
    return;
  }
  // needs to flush to keep disk file in sync
  db_io_.flush();
}