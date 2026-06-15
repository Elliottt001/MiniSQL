#include "page/b_plus_tree_page.h"

bool BPlusTreePage::IsLeafPage() const {
  return page_type_ == IndexPageType::LEAF_PAGE;
}

bool BPlusTreePage::IsRootPage() const {
  return parent_page_id_ == INVALID_PAGE_ID;
}

void BPlusTreePage::SetPageType(IndexPageType page_type) {
  page_type_ = page_type;
}

int BPlusTreePage::GetKeySize() const {
  return key_size_;
}

void BPlusTreePage::SetKeySize(int size) {
  key_size_ = size;
}

int BPlusTreePage::GetSize() const {
  return size_;
}

void BPlusTreePage::SetSize(int size) {
  size_ = size;
}

void BPlusTreePage::IncreaseSize(int amount) {
  size_ += amount;
}

int BPlusTreePage::GetMaxSize() const {
  return max_size_;
}

void BPlusTreePage::SetMaxSize(int size) {
  max_size_ = size;
}

/*
 * For internal pages, the first key slot is unused but still counts as one entry.
 * Min size is therefore ceil((max+1)/2) for internal, ceil(max/2) for leaf.
 * Spec uses max_size/2 as a simple lower-bound which works for both since we
 * trigger split at size > max and merge at size < min.
 */
int BPlusTreePage::GetMinSize() const {
  if (IsRootPage()) {
    // The root has different invariants: an internal root needs >= 2 entries,
    // a leaf root may hold anywhere from 0 to max keys.
    if (IsLeafPage()) return 1;
    return 2;
  }
  if (IsLeafPage()) {
    return (max_size_ + 1) / 2;
  }
  // Internal: at least ceil((max+1)/2) entries (counting dummy first key).
  return (max_size_ + 1) / 2;
}

page_id_t BPlusTreePage::GetParentPageId() const {
  return parent_page_id_;
}

void BPlusTreePage::SetParentPageId(page_id_t parent_page_id) {
  parent_page_id_ = parent_page_id;
}

page_id_t BPlusTreePage::GetPageId() const {
  return page_id_;
}

void BPlusTreePage::SetPageId(page_id_t page_id) {
  page_id_ = page_id;
}

void BPlusTreePage::SetLSN(lsn_t lsn) {
  lsn_ = lsn;
}
