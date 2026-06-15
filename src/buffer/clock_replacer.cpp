#include "buffer/clock_replacer.h"

#include <mutex>

static std::mutex clock_latch;

CLOCKReplacer::CLOCKReplacer(size_t num_pages) : capacity(num_pages) {}

CLOCKReplacer::~CLOCKReplacer() = default;

/**
 * Clock replacement: scan the clock list in circular order. If a frame's
 * reference bit is 1, clear it and advance. If it is 0, evict it.
 */
bool CLOCKReplacer::Victim(frame_id_t *frame_id) {
  std::lock_guard<std::mutex> lock(clock_latch);
  if (clock_list.empty()) {
    return false;
  }
  while (true) {
    auto it = clock_list.begin();
    frame_id_t f = *it;
    auto sit = clock_status.find(f);
    if (sit != clock_status.end() && sit->second == 1) {
      // give second chance: clear ref bit, move to tail
      sit->second = 0;
      clock_list.erase(it);
      clock_list.push_back(f);
    } else {
      *frame_id = f;
      clock_list.erase(it);
      clock_status.erase(f);
      return true;
    }
  }
}

/**
 * Pinning a frame removes it from the replacer entirely — it is in use.
 */
void CLOCKReplacer::Pin(frame_id_t frame_id) {
  std::lock_guard<std::mutex> lock(clock_latch);
  auto sit = clock_status.find(frame_id);
  if (sit == clock_status.end()) {
    return;
  }
  for (auto it = clock_list.begin(); it != clock_list.end(); ++it) {
    if (*it == frame_id) {
      clock_list.erase(it);
      break;
    }
  }
  clock_status.erase(sit);
}

/**
 * Unpinning a frame inserts it into the clock list with reference bit set.
 * Duplicate unpins are no-ops (frame already present).
 */
void CLOCKReplacer::Unpin(frame_id_t frame_id) {
  std::lock_guard<std::mutex> lock(clock_latch);
  if (clock_status.find(frame_id) != clock_status.end()) {
    return;  // already in the replacer
  }
  if (clock_list.size() >= capacity) {
    return;  // capacity exhausted, ignore
  }
  clock_list.push_back(frame_id);
  clock_status[frame_id] = 1;
}

size_t CLOCKReplacer::Size() {
  std::lock_guard<std::mutex> lock(clock_latch);
  return clock_list.size();
}
