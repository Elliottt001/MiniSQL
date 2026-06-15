#include "executor/executors/nested_loop_join_executor.h"

NestedLoopJoinExecutor::NestedLoopJoinExecutor(ExecuteContext *exec_ctx, const NestedLoopJoinPlanNode *plan,
                                               std::unique_ptr<AbstractExecutor> left,
                                               std::unique_ptr<AbstractExecutor> right)
    : AbstractExecutor(exec_ctx),
      plan_(plan),
      left_child_(std::move(left)),
      right_child_(std::move(right)) {}

void NestedLoopJoinExecutor::Init() {
  left_child_->Init();
  right_child_->Init();
  right_buffer_.clear();
  right_cursor_ = 0;
  has_left_ = false;

  Row r;
  RowId rid;
  while (right_child_->Next(&r, &rid)) {
    right_buffer_.push_back(r);
  }
  has_left_ = left_child_->Next(&left_row_, &left_rid_);
}

bool NestedLoopJoinExecutor::AdvanceLeft() {
  right_cursor_ = 0;
  return left_child_->Next(&left_row_, &left_rid_);
}

bool NestedLoopJoinExecutor::Next(Row *row, RowId *rid) {
  const auto &lkey = plan_->GetLeftKey();
  const auto &rkey = plan_->GetRightKey();
  const auto &out_columns = plan_->OutputSchema()->GetColumns();

  while (has_left_) {
    while (right_cursor_ < right_buffer_.size()) {
      const Row &rright = right_buffer_[right_cursor_];
      Field lf = lkey->EvaluateJoin(&left_row_, &rright);
      Field rf = rkey->EvaluateJoin(&left_row_, &rright);
      ++right_cursor_;
      if (lf.CompareEquals(rf) != kTrue) continue;

      std::vector<Field> out_fields;
      out_fields.reserve(out_columns.size());
      for (const auto *col : out_columns) {
        (void)col;
      }
      // Construct output: concatenate left fields, then right fields.
      Row left_copy = left_row_;
      Row right_copy = rright;
      const auto &l_fields = left_copy.GetFields();
      const auto &r_fields = right_copy.GetFields();
      for (const auto *f : l_fields) out_fields.emplace_back(*f);
      for (const auto *f : r_fields) out_fields.emplace_back(*f);
      *row = Row(out_fields);
      *rid = left_rid_;
      return true;
    }
    has_left_ = AdvanceLeft();
  }
  return false;
}
