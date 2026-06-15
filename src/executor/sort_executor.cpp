#include "executor/executors/sort_executor.h"

#include <algorithm>

SortExecutor::SortExecutor(ExecuteContext *exec_ctx, const SortPlanNode *plan,
                           std::unique_ptr<AbstractExecutor> child)
    : AbstractExecutor(exec_ctx), plan_(plan), child_(std::move(child)) {}

void SortExecutor::Init() {
  child_->Init();
  buffer_.clear();
  rids_.clear();
  cursor_ = 0;

  Row r;
  RowId rid;
  while (child_->Next(&r, &rid)) {
    buffer_.push_back(r);
    rids_.push_back(rid);
  }

  const auto &keys = plan_->GetOrderKeys();
  std::vector<size_t> idx(buffer_.size());
  for (size_t i = 0; i < idx.size(); ++i) idx[i] = i;

  std::sort(idx.begin(), idx.end(), [&](size_t a, size_t b) {
    for (const auto &kv : keys) {
      Field fa = kv.first->Evaluate(&buffer_[a]);
      Field fb = kv.first->Evaluate(&buffer_[b]);
      if (fa.CompareEquals(fb) == kTrue) continue;
      bool asc = kv.second;
      bool less = fa.CompareLessThan(fb) == kTrue;
      return asc ? less : !less;
    }
    return false;
  });

  std::vector<Row> srows;
  std::vector<RowId> srids;
  srows.reserve(buffer_.size());
  srids.reserve(rids_.size());
  for (size_t i : idx) {
    srows.push_back(buffer_[i]);
    srids.push_back(rids_[i]);
  }
  buffer_.swap(srows);
  rids_.swap(srids);
}

bool SortExecutor::Next(Row *row, RowId *rid) {
  if (cursor_ >= buffer_.size()) return false;
  *row = buffer_[cursor_];
  *rid = rids_[cursor_];
  ++cursor_;
  return true;
}
