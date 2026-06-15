#include "buffer/buffer_pool_manager.h"

#include "glog/logging.h"
#include "page/bitmap_page.h"

static const char EMPTY_PAGE_DATA[PAGE_SIZE] = {0};

BufferPoolManager::BufferPoolManager(size_t pool_size, DiskManager *disk_manager)
    : pool_size_(pool_size), disk_manager_(disk_manager) {
  pages_ = new Page[pool_size_];
  replacer_ = new LRUReplacer(pool_size_);
  for (size_t i = 0; i < pool_size_; i++) {
    free_list_.emplace_back(i);
  }
}

BufferPoolManager::~BufferPoolManager() {
  for (auto page : page_table_) {
    FlushPage(page.first);
  }
  delete[] pages_;
  delete replacer_;
}

frame_id_t BufferPoolManager::TryToFindFreePage() {
  frame_id_t frame_id = INVALID_FRAME_ID;
  if (!free_list_.empty()) {
    frame_id = free_list_.front();
    free_list_.pop_front();
    return frame_id;
  }
  if (!replacer_->Victim(&frame_id)) {
    return INVALID_FRAME_ID;
  }
  // Evict: write back if dirty, remove from page_table_
  Page &victim = pages_[frame_id];
  if (victim.is_dirty_) {
    disk_manager_->WritePage(victim.page_id_, victim.data_);
    victim.is_dirty_ = false;
  }
  page_table_.erase(victim.page_id_);
  return frame_id;
}

Page *BufferPoolManager::FetchPage(page_id_t page_id) {
  std::scoped_lock<std::recursive_mutex> lock(latch_);
  if (page_id == INVALID_PAGE_ID) {
    return nullptr;
  }
  auto it = page_table_.find(page_id);
  if (it != page_table_.end()) {
    frame_id_t frame_id = it->second;
    Page &p = pages_[frame_id];
    p.pin_count_++;
    replacer_->Pin(frame_id);
    return &p;
  }
  frame_id_t frame_id = TryToFindFreePage();
  if (frame_id == INVALID_FRAME_ID) {
    return nullptr;
  }
  Page &p = pages_[frame_id];
  p.page_id_ = page_id;
  p.pin_count_ = 1;
  p.is_dirty_ = false;
  disk_manager_->ReadPage(page_id, p.data_);
  page_table_[page_id] = frame_id;
  replacer_->Pin(frame_id);
  return &p;
}

Page *BufferPoolManager::NewPage(page_id_t &page_id) {
  std::scoped_lock<std::recursive_mutex> lock(latch_);
  // Check if any frame can be reused (free or victim-able)
  if (free_list_.empty() && replacer_->Size() == 0) {
    return nullptr;
  }
  page_id_t new_page_id = AllocatePage();
  if (new_page_id == INVALID_PAGE_ID) {
    return nullptr;
  }
  frame_id_t frame_id = TryToFindFreePage();
  if (frame_id == INVALID_FRAME_ID) {
    DeallocatePage(new_page_id);
    return nullptr;
  }
  Page &p = pages_[frame_id];
  p.page_id_ = new_page_id;
  p.pin_count_ = 1;
  p.is_dirty_ = false;
  p.ResetMemory();
  page_table_[new_page_id] = frame_id;
  replacer_->Pin(frame_id);
  page_id = new_page_id;
  return &p;
}

bool BufferPoolManager::DeletePage(page_id_t page_id) {
  std::scoped_lock<std::recursive_mutex> lock(latch_);
  auto it = page_table_.find(page_id);
  if (it == page_table_.end()) {
    DeallocatePage(page_id);
    return true;
  }
  frame_id_t frame_id = it->second;
  Page &p = pages_[frame_id];
  if (p.pin_count_ > 0) {
    return false;
  }
  // Remove from replacer (in case it's there) and from page_table_
  replacer_->Pin(frame_id);
  page_table_.erase(it);
  p.is_dirty_ = false;
  p.page_id_ = INVALID_PAGE_ID;
  p.pin_count_ = 0;
  p.ResetMemory();
  free_list_.push_back(frame_id);
  DeallocatePage(page_id);
  return true;
}

bool BufferPoolManager::UnpinPage(page_id_t page_id, bool is_dirty) {
  std::scoped_lock<std::recursive_mutex> lock(latch_);
  auto it = page_table_.find(page_id);
  if (it == page_table_.end()) {
    return false;
  }
  frame_id_t frame_id = it->second;
  Page &p = pages_[frame_id];
  if (p.pin_count_ <= 0) {
    return false;
  }
  p.pin_count_--;
  if (is_dirty) {
    p.is_dirty_ = true;
  }
  if (p.pin_count_ == 0) {
    replacer_->Unpin(frame_id);
  }
  return true;
}

bool BufferPoolManager::FlushPage(page_id_t page_id) {
  std::scoped_lock<std::recursive_mutex> lock(latch_);
  if (page_id == INVALID_PAGE_ID) {
    return false;
  }
  auto it = page_table_.find(page_id);
  if (it == page_table_.end()) {
    return false;
  }
  frame_id_t frame_id = it->second;
  Page &p = pages_[frame_id];
  disk_manager_->WritePage(page_id, p.data_);
  p.is_dirty_ = false;
  return true;
}

page_id_t BufferPoolManager::AllocatePage() {
  int next_page_id = disk_manager_->AllocatePage();
  return next_page_id;
}

void BufferPoolManager::DeallocatePage(__attribute__((unused)) page_id_t page_id) {
  disk_manager_->DeAllocatePage(page_id);
}

bool BufferPoolManager::IsPageFree(page_id_t page_id) {
  return disk_manager_->IsPageFree(page_id);
}

// Only used for debug
bool BufferPoolManager::CheckAllUnpinned() {
  bool res = true;
  for (size_t i = 0; i < pool_size_; i++) {
    if (pages_[i].pin_count_ != 0) {
      res = false;
      LOG(ERROR) << "page " << pages_[i].page_id_ << " pin count:" << pages_[i].pin_count_ << endl;
    }
  }
  return res;
}
