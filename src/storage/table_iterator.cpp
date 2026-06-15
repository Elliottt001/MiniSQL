#include "storage/table_iterator.h"

#include "common/macros.h"
#include "storage/table_heap.h"

TableIterator::TableIterator(TableHeap *table_heap, RowId rid, Txn *txn)
    : table_heap_(table_heap), txn_(txn) {
  if (rid.GetPageId() == INVALID_PAGE_ID) {
    row_ = nullptr;  // end iterator
  } else {
    row_ = new Row(rid);
    // Eagerly load the tuple so operator*/-> are cheap.
    if (table_heap_ != nullptr) {
      table_heap_->GetTuple(row_, txn_);
    }
  }
}

TableIterator::TableIterator(const TableIterator &other)
    : table_heap_(other.table_heap_), txn_(other.txn_) {
  if (other.row_ == nullptr) {
    row_ = nullptr;
  } else {
    row_ = new Row(*other.row_);
  }
}

TableIterator::~TableIterator() {
  delete row_;
  row_ = nullptr;
}

bool TableIterator::operator==(const TableIterator &itr) const {
  if (table_heap_ != itr.table_heap_) return false;
  bool a_end = (row_ == nullptr);
  bool b_end = (itr.row_ == nullptr);
  if (a_end && b_end) return true;
  if (a_end != b_end) return false;
  return row_->GetRowId() == itr.row_->GetRowId();
}

bool TableIterator::operator!=(const TableIterator &itr) const {
  return !(*this == itr);
}

const Row &TableIterator::operator*() {
  ASSERT(row_ != nullptr, "Dereferencing end iterator.");
  return *row_;
}

Row *TableIterator::operator->() {
  ASSERT(row_ != nullptr, "Dereferencing end iterator.");
  return row_;
}

TableIterator &TableIterator::operator=(const TableIterator &itr) noexcept {
  if (this == &itr) return *this;
  delete row_;
  table_heap_ = itr.table_heap_;
  txn_ = itr.txn_;
  if (itr.row_ == nullptr) {
    row_ = nullptr;
  } else {
    row_ = new Row(*itr.row_);
  }
  return *this;
}

// ++iter
TableIterator &TableIterator::operator++() {
  if (row_ == nullptr || table_heap_ == nullptr) return *this;
  RowId cur_rid = row_->GetRowId();
  page_id_t cur_page_id = cur_rid.GetPageId();
  auto *bpm = table_heap_->buffer_pool_manager_;
  auto *page = reinterpret_cast<TablePage *>(bpm->FetchPage(cur_page_id));
  ASSERT(page != nullptr, "operator++: page fetch failed.");

  RowId next_rid;
  page->RLatch();
  bool has_next = page->GetNextTupleRid(cur_rid, &next_rid);
  page->RUnlatch();
  page_id_t next_page_id = page->GetNextPageId();
  bpm->UnpinPage(cur_page_id, false);

  while (!has_next && next_page_id != INVALID_PAGE_ID) {
    auto *np = reinterpret_cast<TablePage *>(bpm->FetchPage(next_page_id));
    ASSERT(np != nullptr, "operator++: next page fetch failed.");
    np->RLatch();
    has_next = np->GetFirstTupleRid(&next_rid);
    np->RUnlatch();
    page_id_t after = np->GetNextPageId();
    bpm->UnpinPage(next_page_id, false);
    next_page_id = after;
  }

  delete row_;
  if (!has_next) {
    row_ = nullptr;
    return *this;
  }
  row_ = new Row(next_rid);
  table_heap_->GetTuple(row_, txn_);
  return *this;
}

// iter++
TableIterator TableIterator::operator++(int) {
  TableIterator copy(*this);
  ++(*this);
  return copy;
}
