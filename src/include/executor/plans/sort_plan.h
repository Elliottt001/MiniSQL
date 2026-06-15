#ifndef MINISQL_SORT_PLAN_H
#define MINISQL_SORT_PLAN_H

#include <string>
#include <utility>
#include <vector>

#include "abstract_plan.h"
#include "planner/expressions/abstract_expression.h"

/**
 * SortPlanNode buffers its child's output, sorts it in-memory by a list of
 * (column expression, ascending?) keys, then yields the sorted rows.
 */
class SortPlanNode : public AbstractPlanNode {
 public:
  using OrderKey = std::pair<AbstractExpressionRef, bool>;  // bool = ascending

  SortPlanNode(const Schema *output, AbstractPlanNodeRef child, std::vector<OrderKey> order_keys)
      : AbstractPlanNode(output, {std::move(child)}), order_keys_(std::move(order_keys)) {}

  PlanType GetType() const override { return PlanType::Sort; }

  AbstractPlanNodeRef GetChildPlan() const { return GetChildAt(0); }

  const std::vector<OrderKey> &GetOrderKeys() const { return order_keys_; }

 private:
  std::vector<OrderKey> order_keys_;
};

#endif  // MINISQL_SORT_PLAN_H
