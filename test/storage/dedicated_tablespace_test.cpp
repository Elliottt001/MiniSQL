// Bonus B.1 - Dedicated tablespace (one file per table / per index).
// Verifies that CatalogManager, when handed a TablespaceRegistry, hosts
// each table and each index in its own file under a single directory, and
// that data persists across restart.
#include "storage/tablespace_registry.h"

#include <algorithm>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include "catalog/catalog.h"
#include "common/config.h"
#include "gtest/gtest.h"
#include "record/column.h"
#include "record/field.h"
#include "record/row.h"
#include "record/schema.h"

namespace fs = std::filesystem;

namespace {

const std::string kRoot = "dedicated_tablespace_test_data";
const std::string kCatalogFile = kRoot + "/catalog.db";

// Build a fresh catalog BPM that has the two reserved pages (catalog meta +
// index roots) allocated, mirroring what DBStorageEngine does in init mode.
struct CatalogStack {
  DiskManager *dm = nullptr;
  BufferPoolManager *bpm = nullptr;
};

CatalogStack OpenCatalog(bool init) {
  if (init) {
    std::error_code ec;
    fs::remove(kCatalogFile, ec);
  }
  CatalogStack s;
  s.dm = new DiskManager(kCatalogFile);
  s.bpm = new BufferPoolManager(64, s.dm);
  if (init) {
    page_id_t pid;
    auto *p1 = s.bpm->NewPage(pid);
    EXPECT_NE(p1, nullptr);
    EXPECT_EQ(pid, CATALOG_META_PAGE_ID);
    s.bpm->UnpinPage(pid, false);
    auto *p2 = s.bpm->NewPage(pid);
    EXPECT_NE(p2, nullptr);
    EXPECT_EQ(pid, INDEX_ROOTS_PAGE_ID);
    s.bpm->UnpinPage(pid, false);
  }
  return s;
}

void CloseCatalog(CatalogStack &s) {
  delete s.bpm;
  delete s.dm;
  s.bpm = nullptr;
  s.dm = nullptr;
}

}  // namespace

TEST(DedicatedTablespaceTest, FilesAreSeparatePerTableAndIndex) {
  fs::create_directories(kRoot);
  // Wipe any prior run.
  for (auto &entry : fs::directory_iterator(kRoot)) {
    std::error_code ec;
    fs::remove(entry.path(), ec);
  }

  CatalogStack stack = OpenCatalog(/*init=*/true);
  auto *registry = new TablespaceRegistry(kRoot, /*init=*/true);
  auto *catalog = new CatalogManager(stack.bpm, nullptr, nullptr, /*init=*/true, registry);

  Txn txn;
  // Two tables, one index on the first table.
  std::vector<Column *> a_cols = {new Column("id", TypeId::kTypeInt, 0, false, false),
                                  new Column("val", TypeId::kTypeInt, 1, false, false)};
  Schema a_schema(a_cols);
  TableInfo *a_info = nullptr;
  ASSERT_EQ(DB_SUCCESS, catalog->CreateTable("alpha", &a_schema, &txn, a_info));

  std::vector<Column *> b_cols = {new Column("id", TypeId::kTypeInt, 0, false, false),
                                  new Column("tag", TypeId::kTypeInt, 1, false, false)};
  Schema b_schema(b_cols);
  TableInfo *b_info = nullptr;
  ASSERT_EQ(DB_SUCCESS, catalog->CreateTable("beta", &b_schema, &txn, b_info));

  // Populate alpha with a few rows.
  for (int i = 0; i < 50; ++i) {
    std::vector<Field> fs{Field(kTypeInt, i), Field(kTypeInt, i * 10)};
    Row r(fs);
    ASSERT_TRUE(a_info->GetTableHeap()->InsertTuple(r, &txn));
  }

  // Create an index on alpha(id) and verify it gets its own file.
  IndexInfo *idx_info = nullptr;
  ASSERT_EQ(DB_SUCCESS,
            catalog->CreateIndex("alpha", "alpha_id_idx", {"id"}, &txn, idx_info, "bptree"));

  // Insert via the index for completeness (CreateIndex already populated).
  ASSERT_NE(idx_info->GetIndex(), nullptr);

  // Check the registry holds one space per table and per index.
  EXPECT_EQ(registry->TableSpaceCount(), 2u);
  EXPECT_EQ(registry->IndexSpaceCount(), 1u);

  // Check files exist on disk with the expected names.
  auto files = registry->ListFiles();
  auto has_file = [&](const std::string &name) {
    return std::find(files.begin(), files.end(), name) != files.end();
  };
  EXPECT_TRUE(has_file("table_0.db"));
  EXPECT_TRUE(has_file("table_1.db"));
  EXPECT_TRUE(has_file("index_0.db"));

  // Catalog file itself lives alongside but is NOT a per-tablespace file.
  EXPECT_TRUE(fs::exists(kCatalogFile));

  // Tear down (order: catalog, then registry, then catalog stack).
  delete catalog;
  delete registry;
  CloseCatalog(stack);
}

TEST(DedicatedTablespaceTest, RestartReadsPerFileTablespaces) {
  // Reuse the directory created in the previous test for restart semantics.
  CatalogStack stack = OpenCatalog(/*init=*/false);
  auto *registry = new TablespaceRegistry(kRoot, /*init=*/false);
  auto *catalog = new CatalogManager(stack.bpm, nullptr, nullptr, /*init=*/false, registry);

  Txn txn;
  TableInfo *a_info = nullptr;
  ASSERT_EQ(DB_SUCCESS, catalog->GetTable("alpha", a_info));
  ASSERT_NE(a_info, nullptr);

  // Walk the heap and verify all 50 rows survived (per-table file persisted).
  int count = 0;
  for (auto it = a_info->GetTableHeap()->Begin(&txn); it != a_info->GetTableHeap()->End(); ++it) {
    ++count;
  }
  EXPECT_EQ(count, 50);

  // Look up via the index file (validates index file persistence).
  IndexInfo *idx_info = nullptr;
  ASSERT_EQ(DB_SUCCESS, catalog->GetIndex("alpha", "alpha_id_idx", idx_info));
  std::vector<Field> key_fields{Field(kTypeInt, 7)};
  Row key_row(key_fields);
  std::vector<RowId> rids;
  ASSERT_EQ(DB_SUCCESS, idx_info->GetIndex()->ScanKey(key_row, rids, &txn));
  ASSERT_EQ(rids.size(), 1u);

  delete catalog;
  delete registry;
  CloseCatalog(stack);
}

TEST(DedicatedTablespaceTest, DropRemovesPerTableFile) {
  CatalogStack stack = OpenCatalog(/*init=*/false);
  auto *registry = new TablespaceRegistry(kRoot, /*init=*/false);
  auto *catalog = new CatalogManager(stack.bpm, nullptr, nullptr, /*init=*/false, registry);

  EXPECT_TRUE(fs::exists(kRoot + "/index_0.db"));
  EXPECT_TRUE(fs::exists(kRoot + "/table_0.db"));

  // Dropping the table cascades into the index drop and removes both files.
  ASSERT_EQ(DB_SUCCESS, catalog->DropTable("alpha"));
  EXPECT_FALSE(fs::exists(kRoot + "/table_0.db"));
  EXPECT_FALSE(fs::exists(kRoot + "/index_0.db"));

  // 'beta' is untouched.
  EXPECT_TRUE(fs::exists(kRoot + "/table_1.db"));

  delete catalog;
  delete registry;
  CloseCatalog(stack);
}
