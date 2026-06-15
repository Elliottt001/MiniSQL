#include "buffer/lru_replacer.h"

LRUReplacer::LRUReplacer(size_t num_pages) : capacity_(num_pages) {}

LRUReplacer::~LRUReplacer() = default;

bool LRUReplacer::Victim(frame_id_t *frame_id) {
  std::scoped_lock<std::mutex> lock(latch_);
  if (lru_list_.empty()) {
    return false;
  }
  frame_id_t victim = lru_list_.front();
  lru_list_.pop_front();
  lru_map_.erase(victim);
  if (frame_id != nullptr) {
    *frame_id = victim;
  }
  return true;
}

void LRUReplacer::Pin(frame_id_t frame_id) {
  std::scoped_lock<std::mutex> lock(latch_);
  auto it = lru_map_.find(frame_id);
  if (it == lru_map_.end()) {
    return;
  }
  lru_list_.erase(it->second);
  lru_map_.erase(it);
}

void LRUReplacer::Unpin(frame_id_t frame_id) {
  std::scoped_lock<std::mutex> lock(latch_);
  if (lru_map_.find(frame_id) != lru_map_.end()) {
    return;  // already in replacer; do not move
  }
  if (lru_list_.size() >= capacity_) {
    return;
  }
  lru_list_.push_back(frame_id);
  auto it = std::prev(lru_list_.end());
  lru_map_[frame_id] = it;
}

size_t LRUReplacer::Size() {
  std::scoped_lock<std::mutex> lock(latch_);
  return lru_list_.size();
}
