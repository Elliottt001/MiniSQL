//
// Created by njz on 2023/2/2.
//
#include "planner/planner.h"

#include "executor/plans/distinct_plan.h"
#include "executor/plans/nested_loop_join_plan.h"
#include "executor/plans/sort_plan.h"

void Planner::PlanQuery(pSyntaxNode ast) {
  switch (ast->type_) {
    case kNodeSelect: {
      auto statement = make_shared<SelectStatement>(ast, context_);
      statement->SyntaxTree2Statement(ast->child_);
      plan_ = PlanSelect(statement);
      return;
    }
    case kNodeInsert: {
      auto statement = make_shared<InsertStatement>(ast, context_);
      statement->SyntaxTree2Statement(ast->child_);
      plan_ = PlanInsert(statement);
      return;
    }
    case kNodeDelete: {
      auto statement = make_shared<DeleteStatement>(ast, context_);
      statement->SyntaxTree2Statement(ast->child_);
      plan_ = PlanDelete(statement);
      return;
    }
    case kNodeUpdate: {
      auto statement = make_shared<UpdateStatement>(ast, context_);
      statement->SyntaxTree2Statement(ast->child_);
      plan_ = PlanUpdate(statement);
      return;
    }
    default:
      throw std::logic_error("the statement is not supported in planner yet");
  }
}
AbstractPlanNodeRef Planner::PlanSelect(std::shared_ptr<SelectStatement> statement) {
  auto out_schema = MakeOutputSchema(statement->column_list_);

  AbstractPlanNodeRef plan;

  // ---- JOIN path ----
  // child layout from grammar: right_table, left_tbl_qual, left_col,
  //                            right_tbl_qual, right_col
  if (statement->join_node_ != nullptr) {
    pSyntaxNode join = statement->join_node_;
    pSyntaxNode c = join->child_;
    std::string right_table = c->val_;
    c = c->next_;
    std::string left_qual = c->val_;
    c = c->next_;
    std::string left_col = c->val_;
    c = c->next_;
    std::string right_qual = c->val_;
    c = c->next_;
    std::string right_col = c->val_;

    TableInfo *left_info = nullptr, *right_info = nullptr;
    context_->GetCatalog()->GetTable(statement->table_name_, left_info);
    if (context_->GetCatalog()->GetTable(right_table, right_info) != DB_SUCCESS) {
      throw std::logic_error("the table " + right_table + " is not exist.");
    }

    // Determine which side of the ON clause references which table.
    bool left_is_first = (left_qual == statement->table_name_);
    std::string lcol_name = left_is_first ? left_col : right_col;
    std::string rcol_name = left_is_first ? right_col : left_col;

    uint32_t lidx = 0, ridx = 0;
    if (left_info->GetSchema()->GetColumnIndex(lcol_name, lidx) != DB_SUCCESS ||
        right_info->GetSchema()->GetColumnIndex(rcol_name, ridx) != DB_SUCCESS) {
      throw std::logic_error("join column not found");
    }
    auto lk = std::make_shared<ColumnValueExpression>(
        0, lidx, left_info->GetSchema()->GetColumn(lidx)->GetType());
    auto rk = std::make_shared<ColumnValueExpression>(
        1, ridx, right_info->GetSchema()->GetColumn(ridx)->GetType());

    auto left_scan =
        std::make_shared<SeqScanPlanNode>(left_info->GetSchema(), statement->table_name_, nullptr);
    auto right_scan = std::make_shared<SeqScanPlanNode>(right_info->GetSchema(), right_table, nullptr);

    // Build a concatenated output schema (left columns then right columns).
    std::vector<Column *> joined;
    for (const auto *col : left_info->GetSchema()->GetColumns()) {
      joined.push_back(new Column(col));
    }
    for (const auto *col : right_info->GetSchema()->GetColumns()) {
      joined.push_back(new Column(col));
    }
    auto *join_schema = new Schema(joined);

    plan = std::make_shared<NestedLoopJoinPlanNode>(join_schema, left_scan, right_scan, lk, rk);
  } else {
    // ---- Single-table scan path (existing logic) ----
    vector<IndexInfo *> indexes;
    vector<IndexInfo *> available_index;
    context_->GetCatalog()->GetTableIndexes(statement->table_name_, indexes);
    for (auto index : indexes) {
      if (index->GetIndexKeySchema()->GetColumns().size() == 1) {
        auto col_id = index->GetIndexKeySchema()->GetColumn(0)->GetTableInd();
        if (std::find(statement->column_in_condition_.begin(), statement->column_in_condition_.end(), col_id) !=
            statement->column_in_condition_.end()) {
          available_index.push_back(index);
        }
      }
    }
    if (available_index.empty() || statement->has_or) {
      plan = make_shared<SeqScanPlanNode>(out_schema, statement->table_name_, statement->where_);
    } else {
      plan = make_shared<IndexScanPlanNode>(
          out_schema, statement->table_name_, available_index,
          available_index.size() != statement->column_in_condition_.size(), statement->where_);
    }
  }

  // ---- GROUP BY single column => DistinctPlan ----
  if (statement->group_by_node_ != nullptr) {
    TableInfo *info = nullptr;
    context_->GetCatalog()->GetTable(statement->table_name_, info);
    auto schema = info->GetSchema();
    pSyntaxNode key_node = statement->group_by_node_->child_;
    uint32_t idx = 0;
    if (schema->GetColumnIndex(key_node->val_, idx) != DB_SUCCESS) {
      throw std::logic_error("group by column not found");
    }
    auto key_expr =
        std::make_shared<ColumnValueExpression>(0, idx, schema->GetColumn(idx)->GetType());
    plan = std::make_shared<DistinctPlanNode>(plan->OutputSchema(), plan,
                                              std::vector<AbstractExpressionRef>{key_expr});
  }

  // ---- ORDER BY => SortPlan ----
  if (statement->order_by_node_ != nullptr) {
    TableInfo *info = nullptr;
    context_->GetCatalog()->GetTable(statement->table_name_, info);
    auto schema = info->GetSchema();
    std::vector<SortPlanNode::OrderKey> keys;
    for (pSyntaxNode item = statement->order_by_node_->child_; item != nullptr; item = item->next_) {
      pSyntaxNode col_node = item->child_;
      uint32_t idx = 0;
      if (schema->GetColumnIndex(col_node->val_, idx) != DB_SUCCESS) {
        throw std::logic_error("order by column not found");
      }
      auto expr =
          std::make_shared<ColumnValueExpression>(0, idx, schema->GetColumn(idx)->GetType());
      bool asc = (item->val_ == nullptr) || (std::string(item->val_) == "asc");
      keys.emplace_back(expr, asc);
    }
    plan = std::make_shared<SortPlanNode>(plan->OutputSchema(), plan, std::move(keys));
  }

  return plan;
}

AbstractPlanNodeRef Planner::PlanInsert(std::shared_ptr<InsertStatement> statement) {
  auto value_plan = std::make_shared<ValuesPlanNode>(nullptr, statement->raw_values_);
  return std::make_shared<InsertPlanNode>(nullptr, value_plan, statement->table_name_);
}

AbstractPlanNodeRef Planner::PlanDelete(std::shared_ptr<DeleteStatement> statement) {
  TableInfo *info = nullptr;
  context_->GetCatalog()->GetTable(statement->table_name_, info);
  auto scan_plan = make_shared<SeqScanPlanNode>(info->GetSchema(), statement->table_name_, statement->where_);
  return std::make_shared<DeletePlanNode>(info->GetSchema(), scan_plan, statement->table_name_);
}

AbstractPlanNodeRef Planner::PlanUpdate(std::shared_ptr<UpdateStatement> statement) {
  TableInfo *info = nullptr;
  context_->GetCatalog()->GetTable(statement->table_name_, info);
  auto scan_plan = make_shared<SeqScanPlanNode>(info->GetSchema(), statement->table_name_, statement->where_);
  return std::make_shared<UpdatePlanNode>(info->GetSchema(), scan_plan, statement->table_name_,
                                          statement->update_attrs);
}

Schema *Planner::MakeOutputSchema(const vector<std::pair<std::string, AbstractExpressionRef>> &exprs) {
  std::vector<Column *> cols;
  cols.reserve(exprs.size());
  for (const auto &input : exprs) {
    uint32_t col_idx = dynamic_pointer_cast<ColumnValueExpression>(input.second)->GetColIdx();
    if (input.second->GetReturnType() != TypeId::kTypeChar) {
      cols.emplace_back(new Column(input.first, input.second->GetReturnType(), col_idx, false, false));
    } else {
      cols.emplace_back(
          new Column(input.first, input.second->GetReturnType(), MAX_VARCHAR_SIZE, col_idx, false, false));
    }
  }
  return new Schema(cols);
}
