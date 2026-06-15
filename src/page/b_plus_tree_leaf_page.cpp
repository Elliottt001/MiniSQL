#include "page/b_plus_tree_leaf_page.h"

#include <algorithm>

#include "index/generic_key.h"

#define pairs_off (data_)
#define pair_size (GetKeySize() + sizeof(RowId))
#define key_off 0
#define val_off GetKeySize()

void LeafPage::Init(page_id_t page_id, page_id_t parent_id, int key_size, int max_size) {
  SetPageType(IndexPageType::LEAF_PAGE);
  SetPageId(page_id);
  SetParentPageId(parent_id);
  SetKeySize(key_size);
  SetSize(0);
  SetNextPageId(INVALID_PAGE_ID);
  if (max_size == UNDEFINED_SIZE) {
    int pair_capacity = (PAGE_SIZE - LEAF_PAGE_HEADER_SIZE) / (key_size + static_cast<int>(sizeof(RowId)));
    SetMaxSize(pair_capacity);
  } else {
    SetMaxSize(max_size);
  }
  SetLSN();
}

page_id_t LeafPage::GetNextPageId() const {
  return next_page_id_;
}

void LeafPage::SetNextPageId(page_id_t next_page_id) {
  next_page_id_ = next_page_id;
  if (next_page_id == 0) {
    LOG(INFO) << "Fatal error";
  }
}

/*
 * Binary search for the first slot whose key is >= `key`.
 * Returns GetSize() if every key is < `key`.
 */
int LeafPage::KeyIndex(const GenericKey *key, const KeyManager &KM) {
  int lo = 0;
  int hi = GetSize();
  while (lo < hi) {
    int mid = lo + (hi - lo) / 2;
    if (KM.CompareKeys(KeyAt(mid), key) < 0) {
      lo = mid + 1;
    } else {
      hi = mid;
    }
  }
  return lo;
}

GenericKey *LeafPage::KeyAt(int index) {
  return reinterpret_cast<GenericKey *>(pairs_off + index * pair_size + key_off);
}

void LeafPage::SetKeyAt(int index, GenericKey *key) {
  memcpy(pairs_off + index * pair_size + key_off, key, GetKeySize());
}

RowId LeafPage::ValueAt(int index) const {
  return *reinterpret_cast<const RowId *>(pairs_off + index * pair_size + val_off);
}

void LeafPage::SetValueAt(int index, RowId value) {
  *reinterpret_cast<RowId *>(pairs_off + index * pair_size + val_off) = value;
}

void *LeafPage::PairPtrAt(int index) {
  return KeyAt(index);
}

void LeafPage::PairCopy(void *dest, void *src, int pair_num) {
  memcpy(dest, src, pair_num * (GetKeySize() + sizeof(RowId)));
}

std::pair<GenericKey *, RowId> LeafPage::GetItem(int index) { return {KeyAt(index), ValueAt(index)}; }

/*
 * Ordered insert. Returns -1 if key already exists (unique-only tree),
 * otherwise returns size after insertion.
 */
int LeafPage::Insert(GenericKey *key, const RowId &value, const KeyManager &KM) {
  int idx = KeyIndex(key, KM);
  if (idx < GetSize() && KM.CompareKeys(KeyAt(idx), key) == 0) {
    return -1;  // duplicate
  }
  // Shift [idx, size) right by one.
  for (int i = GetSize(); i > idx; --i) {
    PairCopy(PairPtrAt(i), PairPtrAt(i - 1), 1);
  }
  SetKeyAt(idx, key);
  SetValueAt(idx, value);
  IncreaseSize(1);
  return GetSize();
}

/*
 * Move the last ceil(size/2) entries into recipient.
 */
void LeafPage::MoveHalfTo(LeafPage *recipient) {
  int total = GetSize();
  int move_count = total - total / 2;
  int start = total - move_count;
  recipient->CopyNFrom(PairPtrAt(start), move_count);
  IncreaseSize(-move_count);
}

void LeafPage::CopyNFrom(void *src, int size) {
  PairCopy(PairPtrAt(GetSize()), src, size);
  IncreaseSize(size);
}

bool LeafPage::Lookup(const GenericKey *key, RowId &value, const KeyManager &KM) {
  int idx = KeyIndex(key, KM);
  if (idx < GetSize() && KM.CompareKeys(KeyAt(idx), key) == 0) {
    value = ValueAt(idx);
    return true;
  }
  return false;
}

int LeafPage::RemoveAndDeleteRecord(const GenericKey *key, const KeyManager &KM) {
  int idx = KeyIndex(key, KM);
  if (idx >= GetSize() || KM.CompareKeys(KeyAt(idx), key) != 0) {
    return GetSize();
  }
  for (int i = idx; i < GetSize() - 1; ++i) {
    PairCopy(PairPtrAt(i), PairPtrAt(i + 1), 1);
  }
  IncreaseSize(-1);
  return GetSize();
}

void LeafPage::MoveAllTo(LeafPage *recipient) {
  recipient->CopyNFrom(PairPtrAt(0), GetSize());
  recipient->SetNextPageId(GetNextPageId());
  SetSize(0);
}

void LeafPage::MoveFirstToEndOf(LeafPage *recipient) {
  GenericKey *first_key = KeyAt(0);
  RowId first_value = ValueAt(0);
  recipient->CopyLastFrom(first_key, first_value);
  // Shift our entries left by one slot.
  for (int i = 0; i < GetSize() - 1; ++i) {
    PairCopy(PairPtrAt(i), PairPtrAt(i + 1), 1);
  }
  IncreaseSize(-1);
}

void LeafPage::CopyLastFrom(GenericKey *key, const RowId value) {
  SetKeyAt(GetSize(), key);
  SetValueAt(GetSize(), value);
  IncreaseSize(1);
}

void LeafPage::MoveLastToFrontOf(LeafPage *recipient) {
  int last = GetSize() - 1;
  GenericKey *moved_key = KeyAt(last);
  RowId moved_value = ValueAt(last);
  recipient->CopyFirstFrom(moved_key, moved_value);
  IncreaseSize(-1);
}

void LeafPage::CopyFirstFrom(GenericKey *key, const RowId value) {
  for (int i = GetSize(); i > 0; --i) {
    PairCopy(PairPtrAt(i), PairPtrAt(i - 1), 1);
  }
  SetKeyAt(0, key);
  SetValueAt(0, value);
  IncreaseSize(1);
}
