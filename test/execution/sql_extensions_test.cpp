// Tests for B.6 SQL extensions: ORDER BY (SortExecutor),
// GROUP BY single column (DistinctExecutor), INNER JOIN (NestedLoopJoinExecutor).
#include <algorithm>
#include <string>

#include "executor/plans/distinct_plan.h"
#include "executor/plans/insert_plan.h"
#include "executor/plans/nested_loop_join_plan.h"
#include "executor/plans/seq_scan_plan.h"
#include "executor/plans/sort_plan.h"
#include "executor/plans/values_plan.h"
#include "executor_test_util.h"

namespace {

// SELECT id FROM table-1 WHERE id < 20 ORDER BY id DESC
TEST_F(ExecutorTest, OrderByDescTest) {
  TableInfo *table_info;
  GetExecutorContext()->GetCatalog()->GetTable("table-1", table_info);
  const Schema *schema = table_info->GetSchema();
  auto col_id = MakeColumnValueExpression(*schema, 0, "id");
  auto const20 = MakeConstantValueExpression(Field(kTypeInt, 20));
  auto predicate = MakeComparisonExpression(col_id, const20, "<");
  auto out_schema = MakeOutputSchema({{"id", col_id}});
  auto scan = std::make_shared<SeqScanPlanNode>(out_schema, table_info->GetTableName(), predicate);

  std::vector<SortPlanNode::OrderKey> keys{{col_id, /*asc=*/false}};
  auto sort = std::make_shared<SortPlanNode>(out_schema, scan, std::move(keys));

  std::vector<Row> result_set;
  GetExecutionEngine()->ExecutePlan(sort, &result_set, GetTxn(), GetExecutorContext());

  ASSERT_EQ(result_set.size(), 20);
  for (size_t i = 0; i + 1 < result_set.size(); ++i) {
    auto a = result_set[i].GetField(0);
    auto b = result_set[i + 1].GetField(0);
    ASSERT_FALSE(a->CompareLessThan(*b) == kTrue);
  }
  ASSERT_TRUE(result_set.front().GetField(0)->CompareEquals(Field(kTypeInt, 19)) == kTrue);
  ASSERT_TRUE(result_set.back().GetField(0)->CompareEquals(Field(kTypeInt, 0)) == kTrue);
}

// GROUP BY equivalent: SELECT DISTINCT(name) over a small key set.
// We build a tiny table where some rows share the group key, and assert
// DistinctExecutor collapses duplicates.
TEST_F(ExecutorTest, GroupByDistinctTest) {
  auto catalog = GetExecutorContext()->GetCatalog();
  TableInfo *info = nullptr;
  std::vector<Column *> cols = {new Column("g", TypeId::kTypeInt, 0, false, false),
                                new Column("v", TypeId::kTypeInt, 1, false, false)};
  Schema schema(cols);
  catalog->CreateTable("t_group", &schema, GetTxn(), info);

  // Insert (g, v): (1,10), (1,11), (2,20), (3,30), (2,21), (1,12)
  std::vector<std::pair<int, int>> rows{{1, 10}, {1, 11}, {2, 20}, {3, 30}, {2, 21}, {1, 12}};
  for (auto &kv : rows) {
    std::vector<Field> fs{Field(kTypeInt, kv.first), Field(kTypeInt, kv.second)};
    Row r(fs);
    ASSERT_TRUE(info->GetTableHeap()->InsertTuple(r, nullptr));
  }

  auto col_g = MakeColumnValueExpression(*info->GetSchema(), 0, "g");
  auto col_v = MakeColumnValueExpression(*info->GetSchema(), 0, "v");
  auto out_schema = MakeOutputSchema({{"g", col_g}, {"v", col_v}});
  auto scan = std::make_shared<SeqScanPlanNode>(out_schema, "t_group", nullptr);
  std::vector<AbstractExpressionRef> keys{col_g};
  auto dist = std::make_shared<DistinctPlanNode>(out_schema, scan, keys);

  std::vector<Row> result;
  GetExecutionEngine()->ExecutePlan(dist, &result, GetTxn(), GetExecutorContext());

  std::vector<int32_t> got;
  for (auto &r : result) {
    Row &mr = const_cast<Row &>(r);
    got.push_back(std::stoi(mr.GetField(0)->toString()));
  }
  std::sort(got.begin(), got.end());
  ASSERT_EQ(got, (std::vector<int32_t>{1, 2, 3}));
}

// INNER JOIN: t_a(id, val) ⋈ t_b(id, tag) ON t_a.id = t_b.id.
TEST_F(ExecutorTest, NestedLoopJoinTest) {
  auto catalog = GetExecutorContext()->GetCatalog();
  TableInfo *a_info = nullptr;
  TableInfo *b_info = nullptr;
  {
    std::vector<Column *> cols = {new Column("id", TypeId::kTypeInt, 0, false, false),
                                  new Column("val", TypeId::kTypeInt, 1, false, false)};
    Schema sch(cols);
    catalog->CreateTable("t_a", &sch, GetTxn(), a_info);
  }
  {
    std::vector<Column *> cols = {new Column("id", TypeId::kTypeInt, 0, false, false),
                                  new Column("tag", TypeId::kTypeInt, 1, false, false)};
    Schema sch(cols);
    catalog->CreateTable("t_b", &sch, GetTxn(), b_info);
  }

  std::vector<std::pair<int, int>> a_rows{{1, 100}, {2, 200}, {3, 300}, {4, 400}};
  std::vector<std::pair<int, int>> b_rows{{2, 22}, {3, 33}, {3, 333}, {5, 55}};
  for (auto &kv : a_rows) {
    std::vector<Field> fs{Field(kTypeInt, kv.first), Field(kTypeInt, kv.second)};
    Row r(fs);
    ASSERT_TRUE(a_info->GetTableHeap()->InsertTuple(r, nullptr));
  }
  for (auto &kv : b_rows) {
    std::vector<Field> fs{Field(kTypeInt, kv.first), Field(kTypeInt, kv.second)};
    Row r(fs);
    ASSERT_TRUE(b_info->GetTableHeap()->InsertTuple(r, nullptr));
  }

  auto a_scan = std::make_shared<SeqScanPlanNode>(a_info->GetSchema(), "t_a", nullptr);
  auto b_scan = std::make_shared<SeqScanPlanNode>(b_info->GetSchema(), "t_b", nullptr);
  auto a_id = AllocateColumnValueExpression(*a_info->GetSchema(), 0, "id");
  auto b_id = AllocateColumnValueExpression(*b_info->GetSchema(), 1, "id");

  std::vector<Column *> out_cols;
  for (auto *c : a_info->GetSchema()->GetColumns()) out_cols.push_back(new Column(c));
  for (auto *c : b_info->GetSchema()->GetColumns()) out_cols.push_back(new Column(c));
  auto *out_schema = new Schema(out_cols);

  auto join = std::make_shared<NestedLoopJoinPlanNode>(out_schema, a_scan, b_scan, a_id, b_id);

  std::vector<Row> result;
  GetExecutionEngine()->ExecutePlan(join, &result, GetTxn(), GetExecutorContext());

  // Expected matches: (2,200,2,22), (3,300,3,33), (3,300,3,333).
  ASSERT_EQ(result.size(), 3);
  std::vector<std::tuple<int, int, int, int>> got;
  for (auto &r : result) {
    Row &mr = const_cast<Row &>(r);
    got.emplace_back(std::stoi(mr.GetField(0)->toString()),
                     std::stoi(mr.GetField(1)->toString()),
                     std::stoi(mr.GetField(2)->toString()),
                     std::stoi(mr.GetField(3)->toString()));
  }
  std::sort(got.begin(), got.end());
  ASSERT_EQ(got[0], std::make_tuple(2, 200, 2, 22));
  ASSERT_EQ(got[1], std::make_tuple(3, 300, 3, 33));
  ASSERT_EQ(got[2], std::make_tuple(3, 300, 3, 333));

  delete out_schema;
}

}  // namespace
