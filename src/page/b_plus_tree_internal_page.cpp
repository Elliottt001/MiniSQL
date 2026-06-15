#include "page/b_plus_tree_internal_page.h"

#include "index/generic_key.h"

#define pairs_off (data_)
#define pair_size (GetKeySize() + sizeof(page_id_t))
#define key_off 0
#define val_off GetKeySize()

void InternalPage::Init(page_id_t page_id, page_id_t parent_id, int key_size, int max_size) {
  SetPageType(IndexPageType::INTERNAL_PAGE);
  SetPageId(page_id);
  SetParentPageId(parent_id);
  SetKeySize(key_size);
  SetSize(0);
  if (max_size == UNDEFINED_SIZE) {
    // Derive maximum number of pairs we can fit in this page.
    int pair_capacity = (PAGE_SIZE - INTERNAL_PAGE_HEADER_SIZE) / (key_size + static_cast<int>(sizeof(page_id_t)));
    SetMaxSize(pair_capacity);
  } else {
    SetMaxSize(max_size);
  }
  SetLSN();
}

GenericKey *InternalPage::KeyAt(int index) {
  return reinterpret_cast<GenericKey *>(pairs_off + index * pair_size + key_off);
}

void InternalPage::SetKeyAt(int index, GenericKey *key) {
  memcpy(pairs_off + index * pair_size + key_off, key, GetKeySize());
}

page_id_t InternalPage::ValueAt(int index) const {
  return *reinterpret_cast<const page_id_t *>(pairs_off + index * pair_size + val_off);
}

void InternalPage::SetValueAt(int index, page_id_t value) {
  *reinterpret_cast<page_id_t *>(pairs_off + index * pair_size + val_off) = value;
}

int InternalPage::ValueIndex(const page_id_t &value) const {
  for (int i = 0; i < GetSize(); ++i) {
    if (ValueAt(i) == value)
      return i;
  }
  return -1;
}

void *InternalPage::PairPtrAt(int index) {
  return KeyAt(index);
}

void InternalPage::PairCopy(void *dest, void *src, int pair_num) {
  memcpy(dest, src, pair_num * (GetKeySize() + sizeof(page_id_t)));
}

/*
 * Find the child page_id whose subtree might contain `key`.
 * Skip slot 0 (its key is unused). Binary search on slots [1, size-1] for
 * the last index i where KeyAt(i) <= key; return ValueAt(i). If key < KeyAt(1),
 * return ValueAt(0).
 */
page_id_t InternalPage::Lookup(const GenericKey *key, const KeyManager &KM) {
  int lo = 1;
  int hi = GetSize() - 1;
  int target = 0;  // default: smaller than every separator, descend leftmost child
  while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;
    int cmp = KM.CompareKeys(KeyAt(mid), key);
    if (cmp <= 0) {
      target = mid;
      lo = mid + 1;
    } else {
      hi = mid - 1;
    }
  }
  return ValueAt(target);
}

void InternalPage::PopulateNewRoot(const page_id_t &old_value, GenericKey *new_key, const page_id_t &new_value) {
  SetValueAt(0, old_value);
  SetKeyAt(1, new_key);
  SetValueAt(1, new_value);
  SetSize(2);
}

int InternalPage::InsertNodeAfter(const page_id_t &old_value, GenericKey *new_key, const page_id_t &new_value) {
  int idx = ValueIndex(old_value);
  ASSERT(idx != -1, "InsertNodeAfter: old_value not found.");
  // Shift entries [idx+1, size) one slot to the right.
  for (int i = GetSize(); i > idx + 1; --i) {
    PairCopy(PairPtrAt(i), PairPtrAt(i - 1), 1);
  }
  SetKeyAt(idx + 1, new_key);
  SetValueAt(idx + 1, new_value);
  IncreaseSize(1);
  return GetSize();
}

/*
 * Move the last ceil(size/2) entries from this page into `recipient`, updating
 * each moved child's parent_page_id to point at `recipient`.
 */
void InternalPage::MoveHalfTo(InternalPage *recipient, BufferPoolManager *buffer_pool_manager) {
  int total = GetSize();
  int move_count = total - total / 2;  // recipient gets ceil(total/2)
  int start = total - move_count;
  recipient->CopyNFrom(PairPtrAt(start), move_count, buffer_pool_manager);
  IncreaseSize(-move_count);
}

void InternalPage::CopyNFrom(void *src, int size, BufferPoolManager *buffer_pool_manager) {
  PairCopy(PairPtrAt(GetSize()), src, size);
  // Re-parent every moved child.
  for (int i = 0; i < size; ++i) {
    page_id_t child_id = ValueAt(GetSize() + i);
    auto *child_page = buffer_pool_manager->FetchPage(child_id);
    auto *child = reinterpret_cast<BPlusTreePage *>(child_page->GetData());
    child->SetParentPageId(GetPageId());
    buffer_pool_manager->UnpinPage(child_id, true);
  }
  IncreaseSize(size);
}

void InternalPage::Remove(int index) {
  int sz = GetSize();
  for (int i = index; i < sz - 1; ++i) {
    PairCopy(PairPtrAt(i), PairPtrAt(i + 1), 1);
  }
  IncreaseSize(-1);
}

page_id_t InternalPage::RemoveAndReturnOnlyChild() {
  ASSERT(GetSize() == 1, "RemoveAndReturnOnlyChild: expected size 1.");
  page_id_t only = ValueAt(0);
  IncreaseSize(-1);
  return only;
}

void InternalPage::MoveAllTo(InternalPage *recipient, GenericKey *middle_key, BufferPoolManager *buffer_pool_manager) {
  // Place middle_key in this node's slot 0 (currently an unused dummy) so
  // CopyNFrom moves it together with the rest of the pairs.
  SetKeyAt(0, middle_key);
  recipient->CopyNFrom(PairPtrAt(0), GetSize(), buffer_pool_manager);
  SetSize(0);
}

void InternalPage::MoveFirstToEndOf(InternalPage *recipient, GenericKey *middle_key,
                                    BufferPoolManager *buffer_pool_manager) {
  // `this` is the right sibling, recipient is the left sibling.
  // Move (middle_key, ValueAt(0)) to the end of recipient.
  // After the move, this's slot-0 value becomes the old slot-1 value, and the
  // caller must update the parent separator to this's old KeyAt(1).
  page_id_t moved_value = ValueAt(0);
  recipient->CopyLastFrom(middle_key, moved_value, buffer_pool_manager);
  // Shift our entries left by one slot.
  for (int i = 0; i < GetSize() - 1; ++i) {
    PairCopy(PairPtrAt(i), PairPtrAt(i + 1), 1);
  }
  IncreaseSize(-1);
}

void InternalPage::CopyLastFrom(GenericKey *key, page_id_t value, BufferPoolManager *buffer_pool_manager) {
  SetKeyAt(GetSize(), key);
  SetValueAt(GetSize(), value);
  IncreaseSize(1);
  // Reparent the moved child.
  auto *child_page = buffer_pool_manager->FetchPage(value);
  auto *child = reinterpret_cast<BPlusTreePage *>(child_page->GetData());
  child->SetParentPageId(GetPageId());
  buffer_pool_manager->UnpinPage(value, true);
}

void InternalPage::MoveLastToFrontOf(InternalPage *recipient, GenericKey *middle_key,
                                     BufferPoolManager *buffer_pool_manager) {
  // `this` is the left sibling, recipient is the right sibling.
  // Move (KeyAt(size-1), ValueAt(size-1)) to the front of recipient.
  // After the move, recipient's slot 0 holds the moved value (key slot remains
  // a dummy), and what used to be recipient's slot 0 shifts to slot 1 with the
  // separator key = middle_key. Caller updates the parent separator to the
  // moved key.
  int last = GetSize() - 1;
  page_id_t moved_value = ValueAt(last);
  recipient->CopyFirstFrom(moved_value, buffer_pool_manager);
  // The shift inside CopyFirstFrom moved old slot 0 to slot 1, but that slot's
  // key is unused (dummy). Restore the invariant: the separator key for the
  // entry now at slot 1 is `middle_key`.
  recipient->SetKeyAt(1, middle_key);
  IncreaseSize(-1);
}

void InternalPage::CopyFirstFrom(page_id_t value, BufferPoolManager *buffer_pool_manager) {
  // Shift entries [0, size) right by one slot.
  for (int i = GetSize(); i > 0; --i) {
    PairCopy(PairPtrAt(i), PairPtrAt(i - 1), 1);
  }
  SetValueAt(0, value);
  IncreaseSize(1);
  // Reparent.
  auto *child_page = buffer_pool_manager->FetchPage(value);
  auto *child = reinterpret_cast<BPlusTreePage *>(child_page->GetData());
  child->SetParentPageId(GetPageId());
  buffer_pool_manager->UnpinPage(value, true);
}
