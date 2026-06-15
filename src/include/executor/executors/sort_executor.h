#ifndef MINISQL_SORT_EXECUTOR_H
#define MINISQL_SORT_EXECUTOR_H

#include <memory>
#include <vector>

#include "executor/execute_context.h"
#include "executor/executors/abstract_executor.h"
#include "executor/plans/sort_plan.h"

class SortExecutor : public AbstractExecutor {
 public:
  SortExecutor(ExecuteContext *exec_ctx, const SortPlanNode *plan, std::unique_ptr<AbstractExecutor> child);

  void Init() override;
  bool Next(Row *row, RowId *rid) override;

  const Schema *GetOutputSchema() const override { return plan_->OutputSchema(); }

 private:
  const SortPlanNode *plan_;
  std::unique_ptr<AbstractExecutor> child_;
  std::vector<Row> buffer_;
  std::vector<RowId> rids_;
  size_t cursor_{0};
};

#endif  // MINISQL_SORT_EXECUTOR_H
