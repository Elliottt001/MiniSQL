#include "page/bitmap_page.h"

#include "glog/logging.h"

template <size_t PageSize>
bool BitmapPage<PageSize>::AllocatePage(uint32_t &page_offset) {
  if (page_allocated_ >= GetMaxSupportedSize()) {
    return false;
  }
  // Try next_free_page_ first
  if (next_free_page_ < GetMaxSupportedSize() &&
      IsPageFreeLow(next_free_page_ / 8, next_free_page_ % 8)) {
    page_offset = next_free_page_;
  } else {
    // Linear scan to find a free bit
    uint32_t found = GetMaxSupportedSize();
    for (uint32_t i = 0; i < GetMaxSupportedSize(); ++i) {
      if (IsPageFreeLow(i / 8, i % 8)) {
        found = i;
        break;
      }
    }
    if (found == GetMaxSupportedSize()) {
      return false;
    }
    page_offset = found;
  }
  // Mark allocated
  bytes[page_offset / 8] |= static_cast<unsigned char>(1u << (page_offset % 8));
  page_allocated_++;

  // Update next_free_page_ to the next free bit after page_offset
  uint32_t scan = page_offset + 1;
  while (scan < GetMaxSupportedSize() && !IsPageFreeLow(scan / 8, scan % 8)) {
    scan++;
  }
  next_free_page_ = scan;
  return true;
}

template <size_t PageSize>
bool BitmapPage<PageSize>::DeAllocatePage(uint32_t page_offset) {
  if (page_offset >= GetMaxSupportedSize()) {
    return false;
  }
  if (IsPageFreeLow(page_offset / 8, page_offset % 8)) {
    return false;  // already free
  }
  bytes[page_offset / 8] &= static_cast<unsigned char>(~(1u << (page_offset % 8)));
  page_allocated_--;
  if (page_offset < next_free_page_) {
    next_free_page_ = page_offset;
  }
  return true;
}

template <size_t PageSize>
bool BitmapPage<PageSize>::IsPageFree(uint32_t page_offset) const {
  if (page_offset >= GetMaxSupportedSize()) {
    return false;
  }
  return IsPageFreeLow(page_offset / 8, page_offset % 8);
}

template <size_t PageSize>
bool BitmapPage<PageSize>::IsPageFreeLow(uint32_t byte_index, uint8_t bit_index) const {
  return (bytes[byte_index] & static_cast<unsigned char>(1u << bit_index)) == 0;
}

template class BitmapPage<64>;

template class BitmapPage<128>;

template class BitmapPage<256>;

template class BitmapPage<512>;

template class BitmapPage<1024>;

template class BitmapPage<2048>;

template class BitmapPage<4096>;
