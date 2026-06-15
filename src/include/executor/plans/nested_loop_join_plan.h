#ifndef MINISQL_NESTED_LOOP_JOIN_PLAN_H
#define MINISQL_NESTED_LOOP_JOIN_PLAN_H

#include <utility>

#include "abstract_plan.h"
#include "planner/expressions/abstract_expression.h"

/**
 * NestedLoopJoinPlanNode performs INNER JOIN with an equality predicate
 * `left_key = right_key`. Children: child(0) = left, child(1) = right.
 */
class NestedLoopJoinPlanNode : public AbstractPlanNode {
 public:
  NestedLoopJoinPlanNode(const Schema *output, AbstractPlanNodeRef left, AbstractPlanNodeRef right,
                          AbstractExpressionRef left_key, AbstractExpressionRef right_key)
      : AbstractPlanNode(output, {std::move(left), std::move(right)}),
        left_key_(std::move(left_key)),
        right_key_(std::move(right_key)) {}

  PlanType GetType() const override { return PlanType::NestedLoopJoin; }

  AbstractPlanNodeRef GetLeftPlan() const { return GetChildAt(0); }
  AbstractPlanNodeRef GetRightPlan() const { return GetChildAt(1); }

  AbstractExpressionRef GetLeftKey() const { return left_key_; }
  AbstractExpressionRef GetRightKey() const { return right_key_; }

 private:
  AbstractExpressionRef left_key_;
  AbstractExpressionRef right_key_;
};

#endif  // MINISQL_NESTED_LOOP_JOIN_PLAN_H
