#include "executor/execute_engine.h"

#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>

#include <chrono>
#include <fstream>
#include <set>

#include "common/result_writer.h"
#include "executor/executors/delete_executor.h"
#include "executor/executors/distinct_executor.h"
#include "executor/executors/index_scan_executor.h"
#include "executor/executors/insert_executor.h"
#include "executor/executors/nested_loop_join_executor.h"
#include "executor/executors/seq_scan_executor.h"
#include "executor/executors/sort_executor.h"
#include "executor/executors/update_executor.h"
#include "executor/executors/values_executor.h"
#include "glog/logging.h"
#include "planner/planner.h"
#include "utils/utils.h"

extern "C" {
int yyparse(void);
#include "parser/minisql_lex.h"
#include "parser/parser.h"
}

ExecuteEngine::ExecuteEngine() {
  char path[] = "./databases";
  DIR *dir;
  if ((dir = opendir(path)) == nullptr) {
    mkdir("./databases", 0777);
    dir = opendir(path);
  }
  /** When you have completed all the code for
   *  the test, run it using main.cpp and uncomment
   *  this part of the code.
  struct dirent *stdir;
  while((stdir = readdir(dir)) != nullptr) {
    if( strcmp( stdir->d_name , "." ) == 0 ||
        strcmp( stdir->d_name , "..") == 0 ||
        stdir->d_name[0] == '.')
      continue;
    dbs_[stdir->d_name] = new DBStorageEngine(stdir->d_name, false);
  }
   **/
  closedir(dir);
}

std::unique_ptr<AbstractExecutor> ExecuteEngine::CreateExecutor(ExecuteContext *exec_ctx,
                                                                const AbstractPlanNodeRef &plan) {
  switch (plan->GetType()) {
    // Create a new sequential scan executor
    case PlanType::SeqScan: {
      return std::make_unique<SeqScanExecutor>(exec_ctx, dynamic_cast<const SeqScanPlanNode *>(plan.get()));
    }
    // Create a new index scan executor
    case PlanType::IndexScan: {
      return std::make_unique<IndexScanExecutor>(exec_ctx, dynamic_cast<const IndexScanPlanNode *>(plan.get()));
    }
    // Create a new update executor
    case PlanType::Update: {
      auto update_plan = dynamic_cast<const UpdatePlanNode *>(plan.get());
      auto child_executor = CreateExecutor(exec_ctx, update_plan->GetChildPlan());
      return std::make_unique<UpdateExecutor>(exec_ctx, update_plan, std::move(child_executor));
    }
      // Create a new delete executor
    case PlanType::Delete: {
      auto delete_plan = dynamic_cast<const DeletePlanNode *>(plan.get());
      auto child_executor = CreateExecutor(exec_ctx, delete_plan->GetChildPlan());
      return std::make_unique<DeleteExecutor>(exec_ctx, delete_plan, std::move(child_executor));
    }
    case PlanType::Insert: {
      auto insert_plan = dynamic_cast<const InsertPlanNode *>(plan.get());
      auto child_executor = CreateExecutor(exec_ctx, insert_plan->GetChildPlan());
      return std::make_unique<InsertExecutor>(exec_ctx, insert_plan, std::move(child_executor));
    }
    case PlanType::Values: {
      return std::make_unique<ValuesExecutor>(exec_ctx, dynamic_cast<const ValuesPlanNode *>(plan.get()));
    }
    case PlanType::Sort: {
      auto sort_plan = dynamic_cast<const SortPlanNode *>(plan.get());
      auto child = CreateExecutor(exec_ctx, sort_plan->GetChildPlan());
      return std::make_unique<SortExecutor>(exec_ctx, sort_plan, std::move(child));
    }
    case PlanType::Distinct: {
      auto dist_plan = dynamic_cast<const DistinctPlanNode *>(plan.get());
      auto child = CreateExecutor(exec_ctx, dist_plan->GetChildPlan());
      return std::make_unique<DistinctExecutor>(exec_ctx, dist_plan, std::move(child));
    }
    case PlanType::NestedLoopJoin: {
      auto join_plan = dynamic_cast<const NestedLoopJoinPlanNode *>(plan.get());
      auto l = CreateExecutor(exec_ctx, join_plan->GetLeftPlan());
      auto r = CreateExecutor(exec_ctx, join_plan->GetRightPlan());
      return std::make_unique<NestedLoopJoinExecutor>(exec_ctx, join_plan, std::move(l), std::move(r));
    }
    default:
      throw std::logic_error("Unsupported plan type.");
  }
}

dberr_t ExecuteEngine::ExecutePlan(const AbstractPlanNodeRef &plan, std::vector<Row> *result_set, Txn *txn,
                                   ExecuteContext *exec_ctx) {
  // Construct the executor for the abstract plan node
  auto executor = CreateExecutor(exec_ctx, plan);

  try {
    executor->Init();
    RowId rid{};
    Row row{};
    while (executor->Next(&row, &rid)) {
      if (result_set != nullptr) {
        result_set->push_back(row);
      }
    }
  } catch (const exception &ex) {
    std::cout << "Error Encountered in Executor Execution: " << ex.what() << std::endl;
    if (result_set != nullptr) {
      result_set->clear();
    }
    return DB_FAILED;
  }
  return DB_SUCCESS;
}

dberr_t ExecuteEngine::Execute(pSyntaxNode ast) {
  if (ast == nullptr) {
    return DB_FAILED;
  }
  auto start_time = std::chrono::system_clock::now();
  unique_ptr<ExecuteContext> context(nullptr);
  if (!current_db_.empty()) context = dbs_[current_db_]->MakeExecuteContext(nullptr);
  switch (ast->type_) {
    case kNodeCreateDB:
      return ExecuteCreateDatabase(ast, context.get());
    case kNodeDropDB:
      return ExecuteDropDatabase(ast, context.get());
    case kNodeShowDB:
      return ExecuteShowDatabases(ast, context.get());
    case kNodeUseDB:
      return ExecuteUseDatabase(ast, context.get());
    case kNodeShowTables:
      return ExecuteShowTables(ast, context.get());
    case kNodeCreateTable:
      return ExecuteCreateTable(ast, context.get());
    case kNodeDropTable:
      return ExecuteDropTable(ast, context.get());
    case kNodeShowIndexes:
      return ExecuteShowIndexes(ast, context.get());
    case kNodeCreateIndex:
      return ExecuteCreateIndex(ast, context.get());
    case kNodeDropIndex:
      return ExecuteDropIndex(ast, context.get());
    case kNodeTrxBegin:
      return ExecuteTrxBegin(ast, context.get());
    case kNodeTrxCommit:
      return ExecuteTrxCommit(ast, context.get());
    case kNodeTrxRollback:
      return ExecuteTrxRollback(ast, context.get());
    case kNodeExecFile:
      return ExecuteExecfile(ast, context.get());
    case kNodeQuit:
      return ExecuteQuit(ast, context.get());
    default:
      break;
  }
  // Plan the query.
  Planner planner(context.get());
  std::vector<Row> result_set{};
  try {
    planner.PlanQuery(ast);
    // Execute the query.
    ExecutePlan(planner.plan_, &result_set, nullptr, context.get());
  } catch (const exception &ex) {
    std::cout << "Error Encountered in Planner: " << ex.what() << std::endl;
    return DB_FAILED;
  }
  auto stop_time = std::chrono::system_clock::now();
  double duration_time =
      double((std::chrono::duration_cast<std::chrono::milliseconds>(stop_time - start_time)).count());
  // Return the result set as string.
  std::stringstream ss;
  ResultWriter writer(ss);

  if (planner.plan_->GetType() == PlanType::SeqScan || planner.plan_->GetType() == PlanType::IndexScan ||
      planner.plan_->GetType() == PlanType::Sort || planner.plan_->GetType() == PlanType::Distinct ||
      planner.plan_->GetType() == PlanType::NestedLoopJoin) {
    auto schema = planner.plan_->OutputSchema();
    auto num_of_columns = schema->GetColumnCount();
    if (!result_set.empty()) {
      // find the max width for each column
      vector<int> data_width(num_of_columns, 0);
      for (const auto &row : result_set) {
        for (uint32_t i = 0; i < num_of_columns; i++) {
          data_width[i] = max(data_width[i], int(row.GetField(i)->toString().size()));
        }
      }
      int k = 0;
      for (const auto &column : schema->GetColumns()) {
        data_width[k] = max(data_width[k], int(column->GetName().length()));
        k++;
      }
      // Generate header for the result set.
      writer.Divider(data_width);
      k = 0;
      writer.BeginRow();
      for (const auto &column : schema->GetColumns()) {
        writer.WriteHeaderCell(column->GetName(), data_width[k++]);
      }
      writer.EndRow();
      writer.Divider(data_width);

      // Transforming result set into strings.
      for (const auto &row : result_set) {
        writer.BeginRow();
        for (uint32_t i = 0; i < schema->GetColumnCount(); i++) {
          writer.WriteCell(row.GetField(i)->toString(), data_width[i]);
        }
        writer.EndRow();
      }
      writer.Divider(data_width);
    }
    writer.EndInformation(result_set.size(), duration_time, true);
  } else {
    writer.EndInformation(result_set.size(), duration_time, false);
  }
  std::cout << writer.stream_.rdbuf();
  // todo:: use shared_ptr for schema
  if (ast->type_ == kNodeSelect)
      delete planner.plan_->OutputSchema();
  return DB_SUCCESS;
}

void ExecuteEngine::ExecuteInformation(dberr_t result) {
  switch (result) {
    case DB_ALREADY_EXIST:
      cout << "Database already exists." << endl;
      break;
    case DB_NOT_EXIST:
      cout << "Database not exists." << endl;
      break;
    case DB_TABLE_ALREADY_EXIST:
      cout << "Table already exists." << endl;
      break;
    case DB_TABLE_NOT_EXIST:
      cout << "Table not exists." << endl;
      break;
    case DB_INDEX_ALREADY_EXIST:
      cout << "Index already exists." << endl;
      break;
    case DB_INDEX_NOT_FOUND:
      cout << "Index not exists." << endl;
      break;
    case DB_COLUMN_NAME_NOT_EXIST:
      cout << "Column not exists." << endl;
      break;
    case DB_KEY_NOT_FOUND:
      cout << "Key not exists." << endl;
      break;
    case DB_QUIT:
      cout << "Bye." << endl;
      break;
    default:
      break;
  }
}

dberr_t ExecuteEngine::ExecuteCreateDatabase(pSyntaxNode ast, ExecuteContext *context) {
#ifdef ENABLE_EXECUTE_DEBUG
  LOG(INFO) << "ExecuteCreateDatabase" << std::endl;
#endif
  string db_name = ast->child_->val_;
  if (dbs_.find(db_name) != dbs_.end()) {
    return DB_ALREADY_EXIST;
  }
  dbs_.insert(make_pair(db_name, new DBStorageEngine(db_name, true)));
  return DB_SUCCESS;
}

dberr_t ExecuteEngine::ExecuteDropDatabase(pSyntaxNode ast, ExecuteContext *context) {
#ifdef ENABLE_EXECUTE_DEBUG
  LOG(INFO) << "ExecuteDropDatabase" << std::endl;
#endif
  string db_name = ast->child_->val_;
  if (dbs_.find(db_name) == dbs_.end()) {
    return DB_NOT_EXIST;
  }
  remove(("./databases/" + db_name).c_str());
  delete dbs_[db_name];
  dbs_.erase(db_name);
  if (db_name == current_db_)
    current_db_ = "";
  return DB_SUCCESS;
}

dberr_t ExecuteEngine::ExecuteShowDatabases(pSyntaxNode ast, ExecuteContext *context) {
#ifdef ENABLE_EXECUTE_DEBUG
  LOG(INFO) << "ExecuteShowDatabases" << std::endl;
#endif
  if (dbs_.empty()) {
    cout << "Empty set (0.00 sec)" << endl;
    return DB_SUCCESS;
  }
  int max_width = 8;
  for (const auto &itr : dbs_) {
    if (itr.first.length() > max_width) max_width = itr.first.length();
  }
  cout << "+" << setfill('-') << setw(max_width + 2) << ""
       << "+" << endl;
  cout << "| " << std::left << setfill(' ') << setw(max_width) << "Database"
       << " |" << endl;
  cout << "+" << setfill('-') << setw(max_width + 2) << ""
       << "+" << endl;
  for (const auto &itr : dbs_) {
    cout << "| " << std::left << setfill(' ') << setw(max_width) << itr.first << " |" << endl;
  }
  cout << "+" << setfill('-') << setw(max_width + 2) << ""
       << "+" << endl;
  return DB_SUCCESS;
}

dberr_t ExecuteEngine::ExecuteUseDatabase(pSyntaxNode ast, ExecuteContext *context) {
#ifdef ENABLE_EXECUTE_DEBUG
  LOG(INFO) << "ExecuteUseDatabase" << std::endl;
#endif
  string db_name = ast->child_->val_;
  if (dbs_.find(db_name) != dbs_.end()) {
    current_db_ = db_name;
    cout << "Database changed" << endl;
    return DB_SUCCESS;
  }
  return DB_NOT_EXIST;
}

dberr_t ExecuteEngine::ExecuteShowTables(pSyntaxNode ast, ExecuteContext *context) {
#ifdef ENABLE_EXECUTE_DEBUG
  LOG(INFO) << "ExecuteShowTables" << std::endl;
#endif
  if (current_db_.empty()) {
    cout << "No database selected" << endl;
    return DB_FAILED;
  }
  vector<TableInfo *> tables;
  if (dbs_[current_db_]->catalog_mgr_->GetTables(tables) == DB_FAILED) {
    cout << "Empty set (0.00 sec)" << endl;
    return DB_FAILED;
  }
  string table_in_db("Tables_in_" + current_db_);
  uint max_width = table_in_db.length();
  for (const auto &itr : tables) {
    if (itr->GetTableName().length() > max_width) max_width = itr->GetTableName().length();
  }
  cout << "+" << setfill('-') << setw(max_width + 2) << ""
       << "+" << endl;
  cout << "| " << std::left << setfill(' ') << setw(max_width) << table_in_db << " |" << endl;
  cout << "+" << setfill('-') << setw(max_width + 2) << ""
       << "+" << endl;
  for (const auto &itr : tables) {
    cout << "| " << std::left << setfill(' ') << setw(max_width) << itr->GetTableName() << " |" << endl;
  }
  cout << "+" << setfill('-') << setw(max_width + 2) << ""
       << "+" << endl;
  return DB_SUCCESS;
}

/**
 * AST shape for CREATE TABLE:
 *   kNodeCreateTable
 *     - child: identifier (table name)
 *     - sibling: kNodeColumnDefinitionList
 *         - child: kNodeColumnDefinition (val_ = "unique" or NULL)
 *             - child: identifier (column name)
 *             - sibling: kNodeColumnType (val_ = "int"/"float"/"char")
 *                 - child (only for char): kNodeNumber (length)
 *         - ... (sibling-chained more columns)
 *         - optional kNodeColumnList (val_ = "primary keys")
 *             - child: identifier (primary key col), sibling-chained
 */
dberr_t ExecuteEngine::ExecuteCreateTable(pSyntaxNode ast, ExecuteContext *context) {
#ifdef ENABLE_EXECUTE_DEBUG
  LOG(INFO) << "ExecuteCreateTable" << std::endl;
#endif
  if (current_db_.empty()) {
    std::cout << "No database selected" << std::endl;
    return DB_FAILED;
  }
  if (ast == nullptr || ast->child_ == nullptr) return DB_FAILED;
  std::string table_name = ast->child_->val_;

  // Collect primary key columns and per-column definitions.
  std::set<std::string> primary_keys;
  std::vector<Column *> columns;
  uint32_t col_idx = 0;

  pSyntaxNode def_list = ast->child_->next_;
  for (pSyntaxNode node = def_list ? def_list->child_ : nullptr; node != nullptr; node = node->next_) {
    if (node->type_ == kNodeColumnList && node->val_ != nullptr &&
        std::string(node->val_) == "primary keys") {
      for (pSyntaxNode pk = node->child_; pk != nullptr; pk = pk->next_) {
        primary_keys.insert(pk->val_);
      }
      continue;
    }
    if (node->type_ != kNodeColumnDefinition) continue;
    bool is_unique = (node->val_ != nullptr && std::string(node->val_) == "unique");
    pSyntaxNode ident = node->child_;
    pSyntaxNode coltype = ident->next_;
    std::string col_name = ident->val_;
    std::string type_str = coltype->val_;
    Column *col = nullptr;
    if (type_str == "int") {
      col = new Column(col_name, TypeId::kTypeInt, col_idx, true, is_unique);
    } else if (type_str == "float") {
      col = new Column(col_name, TypeId::kTypeFloat, col_idx, true, is_unique);
    } else if (type_str == "char") {
      if (coltype->child_ == nullptr) return DB_FAILED;
      int char_len = std::atoi(coltype->child_->val_);
      if (char_len <= 0) {
        std::cout << "Invalid char length." << std::endl;
        return DB_FAILED;
      }
      col = new Column(col_name, TypeId::kTypeChar, static_cast<uint32_t>(char_len), col_idx, true, is_unique);
    } else {
      return DB_FAILED;
    }
    columns.push_back(col);
    ++col_idx;
  }

  // Primary key columns are not nullable; rebuild flagged columns in place.
  for (auto *c : columns) {
    if (primary_keys.count(c->GetName())) {
      Column *replaced = nullptr;
      if (c->GetType() == TypeId::kTypeChar) {
        replaced = new Column(c->GetName(), c->GetType(), c->GetLength(), c->GetTableInd(), false, true);
      } else {
        replaced = new Column(c->GetName(), c->GetType(), c->GetTableInd(), false, true);
      }
      Column *old = c;
      c = replaced;
      // Replace by walking the vector — find old and overwrite.
      for (size_t i = 0; i < columns.size(); ++i) {
        if (columns[i] == old) {
          delete columns[i];
          columns[i] = replaced;
          break;
        }
      }
    }
  }

  auto *schema = new Schema(columns);
  TableInfo *table_info = nullptr;
  auto *catalog = dbs_[current_db_]->catalog_mgr_;
  dberr_t res = catalog->CreateTable(table_name, schema, nullptr, table_info);
  delete schema;
  if (res != DB_SUCCESS) {
    return res;
  }

  // Auto-create indexes on primary keys and any unique column.
  IndexInfo *idx_info = nullptr;
  if (!primary_keys.empty()) {
    std::vector<std::string> pk_cols(primary_keys.begin(), primary_keys.end());
    catalog->CreateIndex(table_name, table_name + "_pk_idx", pk_cols, nullptr, idx_info, "bptree");
  }
  for (const auto *c : table_info->GetSchema()->GetColumns()) {
    if (c->IsUnique() && !primary_keys.count(c->GetName())) {
      catalog->CreateIndex(table_name, table_name + "_" + c->GetName() + "_uniq_idx", {c->GetName()}, nullptr,
                           idx_info, "bptree");
    }
  }
  return DB_SUCCESS;
}

dberr_t ExecuteEngine::ExecuteDropTable(pSyntaxNode ast, ExecuteContext *context) {
#ifdef ENABLE_EXECUTE_DEBUG
  LOG(INFO) << "ExecuteDropTable" << std::endl;
#endif
  if (current_db_.empty()) {
    std::cout << "No database selected" << std::endl;
    return DB_FAILED;
  }
  if (ast == nullptr || ast->child_ == nullptr) return DB_FAILED;
  std::string table_name = ast->child_->val_;
  return dbs_[current_db_]->catalog_mgr_->DropTable(table_name);
}

dberr_t ExecuteEngine::ExecuteShowIndexes(pSyntaxNode ast, ExecuteContext *context) {
#ifdef ENABLE_EXECUTE_DEBUG
  LOG(INFO) << "ExecuteShowIndexes" << std::endl;
#endif
  if (current_db_.empty()) {
    std::cout << "No database selected" << std::endl;
    return DB_FAILED;
  }
  auto *catalog = dbs_[current_db_]->catalog_mgr_;
  std::vector<TableInfo *> tables;
  catalog->GetTables(tables);
  std::cout << "Indexes:" << std::endl;
  for (auto *t : tables) {
    std::vector<IndexInfo *> idxs;
    if (catalog->GetTableIndexes(t->GetTableName(), idxs) != DB_SUCCESS) continue;
    for (auto *idx : idxs) {
      std::cout << "  " << t->GetTableName() << "." << idx->GetIndexName() << std::endl;
    }
  }
  return DB_SUCCESS;
}

/**
 * AST shape for CREATE INDEX:
 *   kNodeCreateIndex
 *     - child: identifier (index name)
 *     - sibling: identifier (table name)
 *     - sibling: kNodeColumnList "index keys"
 *         - child: identifier (column), sibling-chained
 *     - optional sibling: kNodeIndexType with child identifier
 */
dberr_t ExecuteEngine::ExecuteCreateIndex(pSyntaxNode ast, ExecuteContext *context) {
#ifdef ENABLE_EXECUTE_DEBUG
  LOG(INFO) << "ExecuteCreateIndex" << std::endl;
#endif
  if (current_db_.empty()) {
    std::cout << "No database selected" << std::endl;
    return DB_FAILED;
  }
  if (ast == nullptr || ast->child_ == nullptr) return DB_FAILED;
  pSyntaxNode idx_node = ast->child_;
  pSyntaxNode table_node = idx_node->next_;
  pSyntaxNode keys_node = table_node ? table_node->next_ : nullptr;
  if (table_node == nullptr || keys_node == nullptr) return DB_FAILED;
  std::string index_name = idx_node->val_;
  std::string table_name = table_node->val_;
  std::vector<std::string> keys;
  for (pSyntaxNode k = keys_node->child_; k != nullptr; k = k->next_) {
    keys.push_back(k->val_);
  }
  std::string index_type = "bptree";
  if (pSyntaxNode type_node = keys_node->next_) {
    if (type_node->type_ == kNodeIndexType && type_node->child_ != nullptr) {
      index_type = type_node->child_->val_;
    }
  }
  IndexInfo *idx_info = nullptr;
  return dbs_[current_db_]->catalog_mgr_->CreateIndex(table_name, index_name, keys, nullptr, idx_info, index_type);
}

dberr_t ExecuteEngine::ExecuteDropIndex(pSyntaxNode ast, ExecuteContext *context) {
#ifdef ENABLE_EXECUTE_DEBUG
  LOG(INFO) << "ExecuteDropIndex" << std::endl;
#endif
  if (current_db_.empty()) {
    std::cout << "No database selected" << std::endl;
    return DB_FAILED;
  }
  if (ast == nullptr || ast->child_ == nullptr) return DB_FAILED;
  std::string index_name = ast->child_->val_;
  // No table_name in DROP INDEX syntax; scan every table.
  auto *catalog = dbs_[current_db_]->catalog_mgr_;
  std::vector<TableInfo *> tables;
  catalog->GetTables(tables);
  for (auto *t : tables) {
    IndexInfo *info = nullptr;
    if (catalog->GetIndex(t->GetTableName(), index_name, info) == DB_SUCCESS) {
      return catalog->DropIndex(t->GetTableName(), index_name);
    }
  }
  return DB_INDEX_NOT_FOUND;
}

dberr_t ExecuteEngine::ExecuteTrxBegin(pSyntaxNode ast, ExecuteContext *context) {
#ifdef ENABLE_EXECUTE_DEBUG
  LOG(INFO) << "ExecuteTrxBegin" << std::endl;
#endif
  return DB_FAILED;
}

dberr_t ExecuteEngine::ExecuteTrxCommit(pSyntaxNode ast, ExecuteContext *context) {
#ifdef ENABLE_EXECUTE_DEBUG
  LOG(INFO) << "ExecuteTrxCommit" << std::endl;
#endif
  return DB_FAILED;
}

dberr_t ExecuteEngine::ExecuteTrxRollback(pSyntaxNode ast, ExecuteContext *context) {
#ifdef ENABLE_EXECUTE_DEBUG
  LOG(INFO) << "ExecuteTrxRollback" << std::endl;
#endif
  return DB_FAILED;
}

/**
 * Read SQL statements from a file and dispatch each statement through Execute().
 * Statements are terminated by ';' and may span multiple lines.
 */
dberr_t ExecuteEngine::ExecuteExecfile(pSyntaxNode ast, ExecuteContext *context) {
#ifdef ENABLE_EXECUTE_DEBUG
  LOG(INFO) << "ExecuteExecfile" << std::endl;
#endif
  if (ast == nullptr || ast->child_ == nullptr) return DB_FAILED;
  std::string file_name = ast->child_->val_;
  std::ifstream in(file_name);
  if (!in.is_open()) {
    std::cout << "Cannot open file: " << file_name << std::endl;
    return DB_FAILED;
  }
  std::string cmd;
  char ch;
  while (in.get(ch)) {
    cmd.push_back(ch);
    if (ch == ';') {
      YY_BUFFER_STATE bp = yy_scan_string(cmd.c_str());
      yy_switch_to_buffer(bp);
      MinisqlParserInit();
      yyparse();
      if (!MinisqlParserGetError()) {
        Execute(MinisqlGetParserRootNode());
      } else {
        std::cout << "Parse error: " << MinisqlParserGetErrorMessage() << std::endl;
      }
      MinisqlParserFinish();
      yy_delete_buffer(bp);
      yylex_destroy();
      cmd.clear();
      // Skip trailing whitespace/newline after the semicolon.
      while (in.peek() == '\n' || in.peek() == '\r' || in.peek() == ' ' || in.peek() == '\t') in.get();
    }
  }
  return DB_SUCCESS;
}

dberr_t ExecuteEngine::ExecuteQuit(pSyntaxNode ast, ExecuteContext *context) {
#ifdef ENABLE_EXECUTE_DEBUG
  LOG(INFO) << "ExecuteQuit" << std::endl;
#endif
  return DB_QUIT;
}
