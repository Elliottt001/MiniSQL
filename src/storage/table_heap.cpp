#include "storage/table_heap.h"

bool TableHeap::InsertTuple(Row &row, Txn *txn) {
  // Reject tuples that can never fit even in an empty page.
  if (row.GetSerializedSize(schema_) >= TablePage::SIZE_MAX_ROW) {
    return false;
  }

  page_id_t cur_page_id = first_page_id_;
  page_id_t prev_page_id = INVALID_PAGE_ID;
  while (cur_page_id != INVALID_PAGE_ID) {
    auto *page = reinterpret_cast<TablePage *>(buffer_pool_manager_->FetchPage(cur_page_id));
    if (page == nullptr) {
      return false;
    }
    page->WLatch();
    bool inserted = page->InsertTuple(row, schema_, txn, lock_manager_, log_manager_);
    page->WUnlatch();
    if (inserted) {
      buffer_pool_manager_->UnpinPage(cur_page_id, true);
      return true;
    }
    prev_page_id = cur_page_id;
    cur_page_id = page->GetNextPageId();
    buffer_pool_manager_->UnpinPage(page->GetTablePageId(), false);
  }

  // Need a new page chained after prev_page_id.
  page_id_t new_page_id;
  auto *new_page = reinterpret_cast<TablePage *>(buffer_pool_manager_->NewPage(new_page_id));
  if (new_page == nullptr) {
    return false;
  }
  new_page->Init(new_page_id, prev_page_id, log_manager_, txn);

  // Link previous tail to the new page.
  if (prev_page_id != INVALID_PAGE_ID) {
    auto *prev_page = reinterpret_cast<TablePage *>(buffer_pool_manager_->FetchPage(prev_page_id));
    prev_page->WLatch();
    prev_page->SetNextPageId(new_page_id);
    prev_page->WUnlatch();
    buffer_pool_manager_->UnpinPage(prev_page_id, true);
  }

  new_page->WLatch();
  bool inserted = new_page->InsertTuple(row, schema_, txn, lock_manager_, log_manager_);
  new_page->WUnlatch();
  buffer_pool_manager_->UnpinPage(new_page_id, true);
  return inserted;
}

bool TableHeap::MarkDelete(const RowId &rid, Txn *txn) {
  // Find the page which contains the tuple.
  auto page = reinterpret_cast<TablePage *>(buffer_pool_manager_->FetchPage(rid.GetPageId()));
  // If the page could not be found, then abort the recovery.
  if (page == nullptr) {
    return false;
  }
  // Otherwise, mark the tuple as deleted.
  page->WLatch();
  page->MarkDelete(rid, txn, lock_manager_, log_manager_);
  page->WUnlatch();
  buffer_pool_manager_->UnpinPage(page->GetTablePageId(), true);
  return true;
}

bool TableHeap::UpdateTuple(Row &row, const RowId &rid, Txn *txn) {
  auto *page = reinterpret_cast<TablePage *>(buffer_pool_manager_->FetchPage(rid.GetPageId()));
  if (page == nullptr) {
    return false;
  }
  Row old_row(rid);
  page->WLatch();
  bool ok = page->UpdateTuple(row, &old_row, schema_, txn, lock_manager_, log_manager_);
  page->WUnlatch();
  if (ok) {
    row.SetRowId(rid);
    buffer_pool_manager_->UnpinPage(page->GetTablePageId(), true);
    return true;
  }
  // Not enough space: fall back to delete + insert (logical update).
  buffer_pool_manager_->UnpinPage(page->GetTablePageId(), false);
  if (!MarkDelete(rid, txn)) {
    return false;
  }
  if (!InsertTuple(row, txn)) {
    RollbackDelete(rid, txn);
    return false;
  }
  ApplyDelete(rid, txn);
  return true;
}

void TableHeap::ApplyDelete(const RowId &rid, Txn *txn) {
  auto *page = reinterpret_cast<TablePage *>(buffer_pool_manager_->FetchPage(rid.GetPageId()));
  ASSERT(page != nullptr, "ApplyDelete: page fetch failed.");
  page->WLatch();
  page->ApplyDelete(rid, txn, log_manager_);
  page->WUnlatch();
  buffer_pool_manager_->UnpinPage(page->GetTablePageId(), true);
}

void TableHeap::RollbackDelete(const RowId &rid, Txn *txn) {
  // Find the page which contains the tuple.
  auto page = reinterpret_cast<TablePage *>(buffer_pool_manager_->FetchPage(rid.GetPageId()));
  assert(page != nullptr);
  // Rollback to delete.
  page->WLatch();
  page->RollbackDelete(rid, txn, log_manager_);
  page->WUnlatch();
  buffer_pool_manager_->UnpinPage(page->GetTablePageId(), true);
}

bool TableHeap::GetTuple(Row *row, Txn *txn) {
  ASSERT(row != nullptr, "GetTuple: row is null.");
  auto *page = reinterpret_cast<TablePage *>(buffer_pool_manager_->FetchPage(row->GetRowId().GetPageId()));
  if (page == nullptr) {
    return false;
  }
  page->RLatch();
  bool ok = page->GetTuple(row, schema_, txn, lock_manager_);
  page->RUnlatch();
  buffer_pool_manager_->UnpinPage(page->GetTablePageId(), false);
  return ok;
}

void TableHeap::DeleteTable(page_id_t page_id) {
  if (page_id != INVALID_PAGE_ID) {
    auto temp_table_page = reinterpret_cast<TablePage *>(buffer_pool_manager_->FetchPage(page_id));  // 删除table_heap
    if (temp_table_page->GetNextPageId() != INVALID_PAGE_ID)
      DeleteTable(temp_table_page->GetNextPageId());
    buffer_pool_manager_->UnpinPage(page_id, false);
    buffer_pool_manager_->DeletePage(page_id);
  } else {
    DeleteTable(first_page_id_);
  }
}

TableIterator TableHeap::Begin(Txn *txn) {
  // Walk the page chain to find the first valid (non-deleted) tuple.
  page_id_t cur_page_id = first_page_id_;
  while (cur_page_id != INVALID_PAGE_ID) {
    auto *page = reinterpret_cast<TablePage *>(buffer_pool_manager_->FetchPage(cur_page_id));
    if (page == nullptr) break;
    RowId first_rid;
    page->RLatch();
    bool has_tuple = page->GetFirstTupleRid(&first_rid);
    page->RUnlatch();
    page_id_t next_page_id = page->GetNextPageId();
    buffer_pool_manager_->UnpinPage(cur_page_id, false);
    if (has_tuple) {
      return TableIterator(this, first_rid, txn);
    }
    cur_page_id = next_page_id;
  }
  return End();
}

TableIterator TableHeap::End() {
  return TableIterator(this, INVALID_ROWID, nullptr);
}
