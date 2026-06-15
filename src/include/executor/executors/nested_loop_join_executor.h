#ifndef MINISQL_NESTED_LOOP_JOIN_EXECUTOR_H
#define MINISQL_NESTED_LOOP_JOIN_EXECUTOR_H

#include <memory>
#include <vector>

#include "executor/execute_context.h"
#include "executor/executors/abstract_executor.h"
#include "executor/plans/nested_loop_join_plan.h"

class NestedLoopJoinExecutor : public AbstractExecutor {
 public:
  NestedLoopJoinExecutor(ExecuteContext *exec_ctx, const NestedLoopJoinPlanNode *plan,
                         std::unique_ptr<AbstractExecutor> left,
                         std::unique_ptr<AbstractExecutor> right);

  void Init() override;
  bool Next(Row *row, RowId *rid) override;

  const Schema *GetOutputSchema() const override { return plan_->OutputSchema(); }

 private:
  bool AdvanceLeft();

  const NestedLoopJoinPlanNode *plan_;
  std::unique_ptr<AbstractExecutor> left_child_;
  std::unique_ptr<AbstractExecutor> right_child_;

  // Right side is materialised once on Init, then re-scanned per left row.
  std::vector<Row> right_buffer_;
  size_t right_cursor_{0};

  Row left_row_{};
  RowId left_rid_{};
  bool has_left_{false};
};

#endif  // MINISQL_NESTED_LOOP_JOIN_EXECUTOR_H
