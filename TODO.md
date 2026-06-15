# MiniSQL 任务清单

> 根据 `req.md` + 现有框架代码拆解。
> 框架已提供（**不要修改**）：所有 `src/include/**` 头文件、`parser/`、`planner/`、所有算子 .cpp（`seq_scan_executor.cpp` / `index_scan_executor.cpp` / `insert_executor.cpp` / `update_executor.cpp` / `delete_executor.cpp` / `values_executor.cpp`）、`page/header_page.cpp` / `page/table_page.cpp` / `page/index_roots_page.cpp`。
> 本清单仅覆盖标有 `TODO: Student Implement` / `ASSERT(false, "...not implemented")` 的代码位置。每个任务粒度控制在「半天 ~ 1 天」内可完成。
> 状态：`[ ]` 待办 / `[~]` 进行中 / `[x]` 完成

---

## Lab 0：准备

- [x] 0.1 跑通 `cmake -B build && cmake --build build`，确认 `main_test` 能运行
- [x] 0.2 浏览 `src/include/**` 头文件，标注每个待实现 .cpp 对应的接口契约
- [x] 0.3 通读已提供的算子 .cpp 与 `planner/`，理清 Executor 对 CatalogManager / TableHeap / Index 的调用入口

---

## Lab 1：Disk Manager & Buffer Pool Manager

### 1.1 BitmapPage（`src/page/bitmap_page.cpp`，3 个 stub）
- [x] 1.1.1 `AllocatePage(page_offset)`：扫描 bitmap 找空位、标记已用
- [x] 1.1.2 `DeAllocatePage(page_offset)`：清位 + 维护 `next_free_page_`
- [x] 1.1.3 `IsPageFree(page_offset)` + 内部 `IsPageFreeLow` 辅助

### 1.2 DiskManager（`src/storage/disk_manager.cpp`，4 个 stub）
- [x] 1.2.1 `AllocatePage()`：在 meta page 中找未满 extent → bitmap 分配 → 维护 `num_allocated_pages_`
- [x] 1.2.2 `DeAllocatePage(logical_page_id)`：定位所属 bitmap，回收并更新 meta
- [x] 1.2.3 `IsPageFree(logical_page_id)`
- [x] 1.2.4 `MapPageId(logical_page_id) → physical_page_id`（跳过 meta + 各 bitmap 页）
- [x] 1.2.5 编写/补强 `test/storage/disk_manager_test`（跨 extent 边界）

### 1.3 LRUReplacer（`src/buffer/lru_replacer.cpp`，4 个 stub）
- [x] 1.3.1 `Victim(frame_id)`：弹出 LRU 末尾
- [x] 1.3.2 `Pin(frame_id)`：从 LRU 列表移除
- [x] 1.3.3 `Unpin(frame_id)`：加入 LRU 列表头/尾（注意去重）
- [x] 1.3.4 `Size()`
- [x] 1.3.5 跑通 `test/buffer/lru_replacer_test`

### 1.4 BufferPoolManager（`src/buffer/buffer_pool_manager.cpp`，5 个 stub）
- [x] 1.4.1 `FetchPage(page_id)`：命中直接返回；未命中找 free / victim 替换、必要时写回脏页
- [x] 1.4.2 `NewPage(page_id&)`：调用 `disk_manager_->AllocatePage()` + 上述 frame 分配
- [x] 1.4.3 `UnpinPage(page_id, is_dirty)`：`pin_count--` 并按需加入 replacer
- [x] 1.4.4 `FlushPage(page_id)` / `FlushAllPages()` 写回脏页（注意脏标记清理）
- [x] 1.4.5 `DeletePage(page_id)`：pin_count 校验、释放 frame、释盘
- [x] 1.4.6 跑通 `test/buffer/buffer_pool_manager_test`

---

## Lab 2：Record Manager

### 2.1 Types（`src/record/types.cpp`，3 套类型 × 序列化方法均 stub）
- [x] 2.1.1 `TypeInt`：`SerializeTo` / `DeserializeFrom` / `GetSerializedSize` + 6 个比较
- [x] 2.1.2 `TypeFloat`：同上
- [x] 2.1.3 `TypeChar`：同上（注意定长 char(n) 的序列化策略 + 比较）

### 2.2 Column / Schema / Row
- [x] 2.2.1 `Column::SerializeTo` / `DeserializeFrom` / `GetSerializedSize`（`src/record/column.cpp`，3 个 stub）
- [x] 2.2.2 `Schema::SerializeTo` / `DeserializeFrom` / `GetSerializedSize`（`src/record/schema.cpp`）
- [x] 2.2.3 `Row::SerializeTo` / `DeserializeFrom` / `GetSerializedSize`（含 null bitmap，`src/record/row.cpp`）
- [x] 2.2.4 补强 `test/record/*` 测试

### 2.3 Table Heap & Iterator
（`page/table_page.cpp` 已实现，无需改动）
- [x] 2.3.1 `TableHeap::InsertTuple`（沿页链表找空间、首页满则申请新页，`src/storage/table_heap.cpp`）
- [x] 2.3.2 `TableHeap::MarkDelete` / `ApplyDelete` / `RollbackDelete`
- [x] 2.3.3 `TableHeap::UpdateTuple`（原地优先，空间不足则删旧插新）
- [x] 2.3.4 `TableHeap::GetTuple` / `FreeTableHeap` / `DeleteTable`
- [x] 2.3.5 `TableHeap::Begin/End`
- [x] 2.3.6 `TableIterator` 全部方法（`src/storage/table_iterator.cpp`）

---

## Lab 3：Index Manager（B+ Tree）

### 3.1 BPlusTreePage 公共字段（`src/page/b_plus_tree_page.cpp`，6 个 stub）
- [x] 3.1.1 `Init` / `IsLeafPage` / `IsRootPage` / `SetPageType`
- [x] 3.1.2 `GetSize/SetSize/IncreaseSize` / `GetMaxSize/SetMaxSize` / `GetMinSize`
- [x] 3.1.3 `GetParentPageId/SetParentPageId` / `GetPageId/SetPageId`

### 3.2 BPlusTreeInternalPage（`src/page/b_plus_tree_internal_page.cpp`）
- [x] 3.2.1 `Init` / `KeyAt` / `SetKeyAt` / `ValueAt` / `ValueIndex`
- [x] 3.2.2 `Lookup(key)` 二分定位子页
- [x] 3.2.3 `PopulateNewRoot` / `InsertNodeAfter`
- [x] 3.2.4 `Remove` / `RemoveAndReturnOnlyChild`
- [x] 3.2.5 `MoveAllTo` / `MoveHalfTo` / `MoveFirstToEndOf` / `MoveLastToFrontOf`（+ `CopyN`/`CopyLastFrom`/`CopyFirstFrom`）

### 3.3 BPlusTreeLeafPage（`src/page/b_plus_tree_leaf_page.cpp`）
- [x] 3.3.1 `Init` / `KeyAt` / `SetKeyAt` / `KeyIndex` / `GetItem`
- [x] 3.3.2 `Insert(key, value)`（有序插入 + 重复键策略）
- [x] 3.3.3 `Lookup(key, value&)`
- [x] 3.3.4 `RemoveAndDeleteRecord`
- [x] 3.3.5 `MoveHalfTo` / `MoveAllTo` / `MoveFirstToEndOf` / `MoveLastToFrontOf` + `NextPageId` 维护

### 3.4 BPlusTree 主体（`src/index/b_plus_tree.cpp`）
- [x] 3.4.1 `IsEmpty` / `GetValue` 自顶向下检索叶子
- [x] 3.4.2 `Insert` + `StartNewTree`
- [x] 3.4.3 `InsertIntoLeaf` + 叶子 `Split` + `InsertIntoParent`
- [x] 3.4.4 内部节点 `Split`（含父指针修复）
- [x] 3.4.5 `Remove` + `CoalesceOrRedistribute`
- [x] 3.4.6 `Coalesce` 合并 / `Redistribute` 借节点
- [x] 3.4.7 `AdjustRoot`
- [x] 3.4.8 `FindLeafPage`（一般检索 & 范围扫描共用）
- [x] 3.4.9 `UpdateRootPageId` 同步至 `IndexRootsPage`
- [x] 3.4.10 调试用 `Print` / `Check`

### 3.5 IndexIterator（`src/index/index_iterator.cpp`）
- [x] 3.5.1 `operator*` 返回当前 `<key, value>` 对
- [x] 3.5.2 `operator++` 跨叶子页推进 + `IsEnd` / `operator==`

### 3.6 BPlusTreeIndex 适配（`src/index/b_plus_tree_index.cpp`）
- [x] 3.6.1 `InsertEntry` / `RemoveEntry` / `ScanKey`
- [x] 3.6.2 `GetBeginIterator` / `GetBeginIterator(key)` / `GetEndIterator`
- [x] 3.6.3 跑通 `test/index/*` 大数据量与重启用例

---

## Lab 4：Catalog Manager

### 4.1 TableInfo / IndexInfo 元数据
- [x] 4.1.1 `TableMetadata::SerializeTo` / `DeserializeFrom` / `GetSerializedSize`（`src/catalog/table.cpp`）
- [x] 4.1.2 `IndexMetadata::SerializeTo` / `DeserializeFrom` / `GetSerializedSize` + `IndexInfo::Init` 构造 key schema（`src/catalog/indexes.cpp`）

### 4.2 CatalogManager（`src/catalog/catalog.cpp`，14 个 stub）
- [x] 4.2.1 `CatalogMeta::SerializeTo` / `DeserializeFrom` / `GetSerializedSize`
- [x] 4.2.2 构造函数：`init==true` 时初始化 meta page；否则读盘恢复 `table_names_/tables_/index_names_/indexes_` 并 `LoadTable/LoadIndex`
- [x] 4.2.3 `CreateTable`：分配 root page、写回 meta、登记到 map
- [x] 4.2.4 `GetTable` / `GetTables`
- [x] 4.2.5 `CreateIndex`：分配 index_id、构建 BPT、扫表回填已有数据
- [x] 4.2.6 `GetIndex` / `GetTableIndexes`
- [x] 4.2.7 `DropTable`（连带 index 清理）/ `DropIndex`
- [x] 4.2.8 `FlushCatalogMetaPage`
- [x] 4.2.9 `LoadTable` / `LoadIndex`（被构造函数调用）
- [x] 4.2.10 `GetTable(table_id, table_info&)` 便捷重载
- [x] 4.2.11 跑通 `test/catalog/catalog_test` 重启一致性

---

## Lab 5：Execute Engine（`src/executor/execute_engine.cpp`，7 个 stub）

> 算子（SeqScan / IndexScan / Insert / Update / Delete / Values）已由框架实现，本步只需在 `Execute*` 中对接 Catalog → Planner → Executor 调用链。

- [x] 5.1 `ExecuteCreateDatabase` / `ExecuteDropDatabase` / `ExecuteShowDatabases` / `ExecuteUseDatabase` / `ExecuteShowTables`（341/351/361/371/381 处）
- [x] 5.2 `ExecuteCreateIndex`：解析语法树、调用 `CatalogManager::CreateIndex`，扫现有行写入索引（行 412）
- [x] 5.3 `ExecuteDropIndex`：调用 `CatalogManager::DropIndex` 并释放 B+ 树（行 422）
- [x] 5.4 `ExecuteExecfile`：读外部 sql 文件按语句逐条 dispatch（如该位置仍是 stub）
- [x] 5.5 跑通 `test/execution/*` 端到端用例

---

## 测试与验收

- [ ] T.1 各模块单测全绿：`buffer / record / index / catalog / execution`
- [ ] T.2 端到端 SQL：建表 + 插入 1w 条 + 等值/范围 select + delete + update + 重启恢复
- [ ] T.3 边界：主键 / unique 冲突、类型不匹配、空表查询、不存在的表/列
- [ ] T.4 多数据库实例 `USE` 切换
- [ ] T.5 性能对比：1w / 10w 数据下 SeqScan vs IndexScan

---

## 文档与交付

- [ ] D.1 小组总体设计报告（架构图、模块划分、成员分工）
- [ ] D.2 个人详细设计报告（负责模块的数据结构、算法、关键代码、测试）
- [ ] D.3 演示脚本（验收用 SQL 序列）
- [ ] D.4 Git 提交历史整理

---

## Bonus（可选）

- [ ] B.1 独占表空间（每表 / 每索引一文件）
- [ ] B.2 非堆表组织：顺序文件或 B+ 树聚簇
- [x] B.3 Recovery（WAL / Checkpoint，对应 `test/recovery`、`src/include/recovery`）
- [x] B.4 并发控制（对应 `src/concurrency`、`test/concurrency`）
- [x] B.5 ClockReplacer 替代 LRU（头文件 `src/include/buffer/clock_replacer.h` 已留位）
- [ ] B.6 更多 SQL 子集：`ORDER BY` / `GROUP BY` / `JOIN`
