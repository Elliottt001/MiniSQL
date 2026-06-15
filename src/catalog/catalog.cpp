#include "catalog/catalog.h"

#include "storage/tablespace_registry.h"

void CatalogMeta::SerializeTo(char *buf) const {
  ASSERT(GetSerializedSize() <= PAGE_SIZE, "Failed to serialize catalog metadata to disk.");
  MACH_WRITE_UINT32(buf, CATALOG_METADATA_MAGIC_NUM);
  buf += 4;
  MACH_WRITE_UINT32(buf, table_meta_pages_.size());
  buf += 4;
  MACH_WRITE_UINT32(buf, index_meta_pages_.size());
  buf += 4;
  for (auto iter : table_meta_pages_) {
    MACH_WRITE_TO(table_id_t, buf, iter.first);
    buf += 4;
    MACH_WRITE_TO(page_id_t, buf, iter.second);
    buf += 4;
  }
  for (auto iter : index_meta_pages_) {
    MACH_WRITE_TO(index_id_t, buf, iter.first);
    buf += 4;
    MACH_WRITE_TO(page_id_t, buf, iter.second);
    buf += 4;
  }
}

CatalogMeta *CatalogMeta::DeserializeFrom(char *buf) {
  // check valid
  uint32_t magic_num = MACH_READ_UINT32(buf);
  buf += 4;
  ASSERT(magic_num == CATALOG_METADATA_MAGIC_NUM, "Failed to deserialize catalog metadata from disk.");
  (void)magic_num;
  // get table and index nums
  uint32_t table_nums = MACH_READ_UINT32(buf);
  buf += 4;
  uint32_t index_nums = MACH_READ_UINT32(buf);
  buf += 4;
  // create metadata and read value
  CatalogMeta *meta = new CatalogMeta();
  for (uint32_t i = 0; i < table_nums; i++) {
    auto table_id = MACH_READ_FROM(table_id_t, buf);
    buf += 4;
    auto table_heap_page_id = MACH_READ_FROM(page_id_t, buf);
    buf += 4;
    meta->table_meta_pages_.emplace(table_id, table_heap_page_id);
  }
  for (uint32_t i = 0; i < index_nums; i++) {
    auto index_id = MACH_READ_FROM(index_id_t, buf);
    buf += 4;
    auto index_page_id = MACH_READ_FROM(page_id_t, buf);
    buf += 4;
    meta->index_meta_pages_.emplace(index_id, index_page_id);
  }
  return meta;
}

uint32_t CatalogMeta::GetSerializedSize() const {
  return 4 + 4 + 4 + 8 * static_cast<uint32_t>(table_meta_pages_.size())
         + 8 * static_cast<uint32_t>(index_meta_pages_.size());
}

CatalogMeta::CatalogMeta() {}

CatalogManager::CatalogManager(BufferPoolManager *buffer_pool_manager, LockManager *lock_manager,
                               LogManager *log_manager, bool init, TablespaceRegistry *tablespace_registry)
    : buffer_pool_manager_(buffer_pool_manager),
      lock_manager_(lock_manager),
      log_manager_(log_manager),
      tablespace_registry_(tablespace_registry),
      next_table_id_(0),
      next_index_id_(0) {
  if (init) {
    catalog_meta_ = CatalogMeta::NewInstance();
    FlushCatalogMetaPage();
  } else {
    auto *meta_page = buffer_pool_manager_->FetchPage(CATALOG_META_PAGE_ID);
    catalog_meta_ = CatalogMeta::DeserializeFrom(meta_page->GetData());
    buffer_pool_manager_->UnpinPage(CATALOG_META_PAGE_ID, false);
    // Reload tables before indexes (indexes depend on TableInfo).
    for (auto &kv : *catalog_meta_->GetTableMetaPages()) {
      LoadTable(kv.first, kv.second);
    }
    for (auto &kv : *catalog_meta_->GetIndexMetaPages()) {
      LoadIndex(kv.first, kv.second);
    }
    next_table_id_ = catalog_meta_->GetNextTableId();
    next_index_id_ = catalog_meta_->GetNextIndexId();
  }
}

CatalogManager::~CatalogManager() {
  FlushCatalogMetaPage();
  delete catalog_meta_;
  for (auto iter : tables_) {
    delete iter.second;
  }
  for (auto iter : indexes_) {
    delete iter.second;
  }
}

dberr_t CatalogManager::CreateTable(const string &table_name, TableSchema *schema, Txn *txn, TableInfo *&table_info) {
  if (table_names_.find(table_name) != table_names_.end()) {
    return DB_TABLE_ALREADY_EXIST;
  }
  table_id_t new_table_id = catalog_meta_->GetNextTableId();
  // Deep-copy the schema so the catalog owns its own copy.
  TableSchema *owned_schema = TableSchema::DeepCopySchema(schema);
  BufferPoolManager *table_bpm = (tablespace_registry_ != nullptr)
                                     ? tablespace_registry_->AcquireTableSpace(new_table_id, /*fresh=*/true)
                                     : buffer_pool_manager_;
  TableHeap *table_heap = TableHeap::Create(table_bpm, owned_schema, txn, log_manager_, lock_manager_);
  page_id_t root_page_id = table_heap->GetFirstPageId();

  // Build metadata.
  TableMetadata *meta = TableMetadata::Create(new_table_id, table_name, root_page_id, owned_schema);

  // Allocate a dedicated page to persist the table metadata.
  page_id_t meta_page_id;
  Page *meta_page = buffer_pool_manager_->NewPage(meta_page_id);
  if (meta_page == nullptr) {
    delete meta;
    delete table_heap;
    return DB_FAILED;
  }
  meta->SerializeTo(meta_page->GetData());
  buffer_pool_manager_->UnpinPage(meta_page_id, true);

  TableInfo *info = TableInfo::Create();
  info->Init(meta, table_heap);

  table_names_[table_name] = new_table_id;
  tables_[new_table_id] = info;
  catalog_meta_->table_meta_pages_[new_table_id] = meta_page_id;
  // Reserve an entry in index_names_ for the new table.
  index_names_.emplace(table_name, std::unordered_map<std::string, index_id_t>{});

  if (FlushCatalogMetaPage() != DB_SUCCESS) {
    return DB_FAILED;
  }
  table_info = info;
  next_table_id_ = catalog_meta_->GetNextTableId();
  return DB_SUCCESS;
}

dberr_t CatalogManager::GetTable(const string &table_name, TableInfo *&table_info) {
  auto it = table_names_.find(table_name);
  if (it == table_names_.end()) {
    return DB_TABLE_NOT_EXIST;
  }
  auto info_it = tables_.find(it->second);
  if (info_it == tables_.end()) {
    return DB_TABLE_NOT_EXIST;
  }
  table_info = info_it->second;
  return DB_SUCCESS;
}

dberr_t CatalogManager::GetTables(vector<TableInfo *> &tables) const {
  tables.clear();
  tables.reserve(tables_.size());
  for (auto &kv : tables_) {
    tables.push_back(kv.second);
  }
  return DB_SUCCESS;
}

dberr_t CatalogManager::CreateIndex(const std::string &table_name, const string &index_name,
                                    const std::vector<std::string> &index_keys, Txn *txn, IndexInfo *&index_info,
                                    const string &index_type) {
  auto table_it = table_names_.find(table_name);
  if (table_it == table_names_.end()) {
    return DB_TABLE_NOT_EXIST;
  }
  auto &table_indexes = index_names_[table_name];
  if (table_indexes.find(index_name) != table_indexes.end()) {
    return DB_INDEX_ALREADY_EXIST;
  }
  TableInfo *table_info = tables_[table_it->second];
  Schema *table_schema = table_info->GetSchema();

  // Resolve key columns -> table column indexes.
  std::vector<uint32_t> key_map;
  key_map.reserve(index_keys.size());
  for (const auto &col_name : index_keys) {
    uint32_t col_idx = 0;
    if (table_schema->GetColumnIndex(col_name, col_idx) != DB_SUCCESS) {
      return DB_COLUMN_NAME_NOT_EXIST;
    }
    key_map.push_back(col_idx);
  }

  index_id_t new_index_id = catalog_meta_->GetNextIndexId();
  IndexMetadata *index_meta = IndexMetadata::Create(new_index_id, index_name, table_info->GetTableId(), key_map);

  // Persist index meta page.
  page_id_t meta_page_id;
  Page *meta_page = buffer_pool_manager_->NewPage(meta_page_id);
  if (meta_page == nullptr) {
    delete index_meta;
    return DB_FAILED;
  }
  index_meta->SerializeTo(meta_page->GetData());
  buffer_pool_manager_->UnpinPage(meta_page_id, true);

  IndexInfo *info = IndexInfo::Create();
  BufferPoolManager *index_bpm = (tablespace_registry_ != nullptr)
                                     ? tablespace_registry_->AcquireIndexSpace(new_index_id, /*fresh=*/true)
                                     : buffer_pool_manager_;
  info->Init(index_meta, table_info, index_bpm);

  // Populate the index from existing rows in the table.
  Schema *key_schema = info->GetIndexKeySchema();
  TableHeap *heap = table_info->GetTableHeap();
  for (auto it = heap->Begin(txn); it != heap->End(); ++it) {
    Row key_row;
    it->GetKeyFromRow(table_schema, key_schema, key_row);
    info->GetIndex()->InsertEntry(key_row, it->GetRowId(), txn);
  }

  table_indexes[index_name] = new_index_id;
  indexes_[new_index_id] = info;
  catalog_meta_->index_meta_pages_[new_index_id] = meta_page_id;

  if (FlushCatalogMetaPage() != DB_SUCCESS) {
    return DB_FAILED;
  }
  index_info = info;
  next_index_id_ = catalog_meta_->GetNextIndexId();
  return DB_SUCCESS;
}

dberr_t CatalogManager::GetIndex(const std::string &table_name, const std::string &index_name,
                                 IndexInfo *&index_info) const {
  auto it = index_names_.find(table_name);
  if (it == index_names_.end()) {
    return DB_TABLE_NOT_EXIST;
  }
  auto idx_it = it->second.find(index_name);
  if (idx_it == it->second.end()) {
    return DB_INDEX_NOT_FOUND;
  }
  auto info_it = indexes_.find(idx_it->second);
  if (info_it == indexes_.end()) {
    return DB_INDEX_NOT_FOUND;
  }
  index_info = info_it->second;
  return DB_SUCCESS;
}

dberr_t CatalogManager::GetTableIndexes(const std::string &table_name, std::vector<IndexInfo *> &indexes) const {
  auto it = index_names_.find(table_name);
  if (it == index_names_.end()) {
    return DB_TABLE_NOT_EXIST;
  }
  indexes.clear();
  indexes.reserve(it->second.size());
  for (auto &kv : it->second) {
    auto info_it = indexes_.find(kv.second);
    if (info_it != indexes_.end()) {
      indexes.push_back(info_it->second);
    }
  }
  return DB_SUCCESS;
}

dberr_t CatalogManager::DropTable(const string &table_name) {
  auto it = table_names_.find(table_name);
  if (it == table_names_.end()) {
    return DB_TABLE_NOT_EXIST;
  }
  table_id_t tid = it->second;

  // Drop all indexes on this table first.
  auto idx_map_it = index_names_.find(table_name);
  if (idx_map_it != index_names_.end()) {
    // Collect names first to avoid iterator invalidation.
    std::vector<std::string> idx_names;
    for (auto &kv : idx_map_it->second) idx_names.push_back(kv.first);
    for (auto &name : idx_names) {
      DropIndex(table_name, name);
    }
    index_names_.erase(table_name);
  }

  return DropTable(tid);
}

dberr_t CatalogManager::DropTable(table_id_t table_id) {
  auto info_it = tables_.find(table_id);
  if (info_it == tables_.end()) {
    return DB_TABLE_NOT_EXIST;
  }
  TableInfo *info = info_it->second;
  // Release table heap pages and the metadata page.
  info->GetTableHeap()->FreeTableHeap();

  auto meta_page_it = catalog_meta_->table_meta_pages_.find(table_id);
  if (meta_page_it != catalog_meta_->table_meta_pages_.end()) {
    buffer_pool_manager_->DeletePage(meta_page_it->second);
    catalog_meta_->table_meta_pages_.erase(meta_page_it);
  }

  // Erase from name map.
  for (auto it = table_names_.begin(); it != table_names_.end(); ++it) {
    if (it->second == table_id) {
      table_names_.erase(it);
      break;
    }
  }
  delete info;
  tables_.erase(table_id);
  // Tear down the dedicated tablespace AFTER the TableInfo (and its heap)
  // are gone so the BPM destructor can still flush.
  if (tablespace_registry_ != nullptr) {
    tablespace_registry_->ReleaseTableSpace(table_id);
  }
  FlushCatalogMetaPage();
  return DB_SUCCESS;
}

dberr_t CatalogManager::DropIndex(const string &table_name, const string &index_name) {
  auto idx_map_it = index_names_.find(table_name);
  if (idx_map_it == index_names_.end()) {
    return DB_TABLE_NOT_EXIST;
  }
  auto name_it = idx_map_it->second.find(index_name);
  if (name_it == idx_map_it->second.end()) {
    return DB_INDEX_NOT_FOUND;
  }
  index_id_t idx_id = name_it->second;
  IndexInfo *info = indexes_[idx_id];
  if (info != nullptr) {
    info->GetIndex()->Destroy();
    delete info;
  }
  indexes_.erase(idx_id);
  idx_map_it->second.erase(name_it);
  catalog_meta_->DeleteIndexMetaPage(buffer_pool_manager_, idx_id);
  if (tablespace_registry_ != nullptr) {
    tablespace_registry_->ReleaseIndexSpace(idx_id);
  }
  FlushCatalogMetaPage();
  return DB_SUCCESS;
}

dberr_t CatalogManager::FlushCatalogMetaPage() const {
  auto *page = buffer_pool_manager_->FetchPage(CATALOG_META_PAGE_ID);
  if (page == nullptr) return DB_FAILED;
  catalog_meta_->SerializeTo(page->GetData());
  buffer_pool_manager_->UnpinPage(CATALOG_META_PAGE_ID, true);
  buffer_pool_manager_->FlushPage(CATALOG_META_PAGE_ID);
  return DB_SUCCESS;
}

dberr_t CatalogManager::LoadTable(const table_id_t table_id, const page_id_t page_id) {
  auto *meta_page = buffer_pool_manager_->FetchPage(page_id);
  if (meta_page == nullptr) return DB_FAILED;
  TableMetadata *meta = nullptr;
  TableMetadata::DeserializeFrom(meta_page->GetData(), meta);
  buffer_pool_manager_->UnpinPage(page_id, false);
  if (meta == nullptr) return DB_FAILED;
  BufferPoolManager *table_bpm = (tablespace_registry_ != nullptr)
                                     ? tablespace_registry_->AcquireTableSpace(table_id, /*fresh=*/false)
                                     : buffer_pool_manager_;
  TableHeap *heap = TableHeap::Create(table_bpm, meta->GetFirstPageId(), meta->GetSchema(), log_manager_,
                                      lock_manager_);
  TableInfo *info = TableInfo::Create();
  info->Init(meta, heap);
  table_names_[meta->GetTableName()] = table_id;
  tables_[table_id] = info;
  if (index_names_.find(meta->GetTableName()) == index_names_.end()) {
    index_names_.emplace(meta->GetTableName(), std::unordered_map<std::string, index_id_t>{});
  }
  return DB_SUCCESS;
}

dberr_t CatalogManager::LoadIndex(const index_id_t index_id, const page_id_t page_id) {
  auto *meta_page = buffer_pool_manager_->FetchPage(page_id);
  if (meta_page == nullptr) return DB_FAILED;
  IndexMetadata *meta = nullptr;
  IndexMetadata::DeserializeFrom(meta_page->GetData(), meta);
  buffer_pool_manager_->UnpinPage(page_id, false);
  if (meta == nullptr) return DB_FAILED;
  auto table_it = tables_.find(meta->GetTableId());
  if (table_it == tables_.end()) {
    delete meta;
    return DB_TABLE_NOT_EXIST;
  }
  IndexInfo *info = IndexInfo::Create();
  BufferPoolManager *index_bpm = (tablespace_registry_ != nullptr)
                                     ? tablespace_registry_->AcquireIndexSpace(index_id, /*fresh=*/false)
                                     : buffer_pool_manager_;
  info->Init(meta, table_it->second, index_bpm);
  std::string table_name = table_it->second->GetTableName();
  index_names_[table_name][meta->GetIndexName()] = index_id;
  indexes_[index_id] = info;
  return DB_SUCCESS;
}

dberr_t CatalogManager::GetTable(const table_id_t table_id, TableInfo *&table_info) {
  auto it = tables_.find(table_id);
  if (it == tables_.end()) {
    return DB_TABLE_NOT_EXIST;
  }
  table_info = it->second;
  return DB_SUCCESS;
}
