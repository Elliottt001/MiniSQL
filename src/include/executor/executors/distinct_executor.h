#ifndef MINISQL_DISTINCT_EXECUTOR_H
#define MINISQL_DISTINCT_EXECUTOR_H

#include <memory>
#include <set>
#include <vector>

#include "executor/execute_context.h"
#include "executor/executors/abstract_executor.h"
#include "executor/plans/distinct_plan.h"

class DistinctExecutor : public AbstractExecutor {
 public:
  DistinctExecutor(ExecuteContext *exec_ctx, const DistinctPlanNode *plan, std::unique_ptr<AbstractExecutor> child);

  void Init() override;
  bool Next(Row *row, RowId *rid) override;

  const Schema *GetOutputSchema() const override { return plan_->OutputSchema(); }

 private:
  const DistinctPlanNode *plan_;
  std::unique_ptr<AbstractExecutor> child_;
  // The key is a serialized representation of evaluated key fields.
  std::set<std::string> seen_;
};

#endif  // MINISQL_DISTINCT_EXECUTOR_H
