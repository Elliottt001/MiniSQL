#ifndef MINISQL_DISTINCT_PLAN_H
#define MINISQL_DISTINCT_PLAN_H

#include <utility>
#include <vector>

#include "abstract_plan.h"
#include "planner/expressions/abstract_expression.h"

/**
 * DistinctPlanNode collapses input rows that agree on a key list. We use it
 * to implement `GROUP BY col` (no aggregate functions), which in our SQL
 * subset is equivalent to "yield each distinct value of col".
 */
class DistinctPlanNode : public AbstractPlanNode {
 public:
  DistinctPlanNode(const Schema *output, AbstractPlanNodeRef child, std::vector<AbstractExpressionRef> keys)
      : AbstractPlanNode(output, {std::move(child)}), keys_(std::move(keys)) {}

  PlanType GetType() const override { return PlanType::Distinct; }

  AbstractPlanNodeRef GetChildPlan() const { return GetChildAt(0); }

  const std::vector<AbstractExpressionRef> &GetKeys() const { return keys_; }

 private:
  std::vector<AbstractExpressionRef> keys_;
};

#endif  // MINISQL_DISTINCT_PLAN_H
