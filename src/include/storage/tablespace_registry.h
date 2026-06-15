#ifndef MINISQL_TABLESPACE_REGISTRY_H
#define MINISQL_TABLESPACE_REGISTRY_H

#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "buffer/buffer_pool_manager.h"
#include "common/config.h"
#include "storage/disk_manager.h"

/**
 * TablespaceRegistry implements the "dedicated tablespace" storage layout
 * (Bonus B.1): one file per table and one file per index, all living under
 * a single directory. Each tablespace owns its own DiskManager +
 * BufferPoolManager pair, which can be handed to a TableHeap (per-table) or
 * a BPlusTreeIndex (per-index) constructor.
 *
 * Layout on disk:
 *   <dir>/table_<table_id>.db
 *   <dir>/index_<index_id>.db
 *
 * Page conventions inside a per-index file follow the shared-tablespace
 * layout: logical pid 0 is reserved (unused) and logical pid 1 is the
 * INDEX_ROOTS_PAGE_ID consumed by BPlusTree. Per-table files do not
 * reserve any pages -- TableHeap allocates its first page at logical pid 0.
 */
class TablespaceRegistry {
 public:
  /**
   * @param dir       Directory that hosts the per-tablespace files. Created
   *                  if missing. If `init` is true, any pre-existing
   *                  table_*.db / index_*.db files in the directory are
   *                  removed so the registry starts fresh.
   * @param init      When true, treat this as a fresh database.
   * @param pool_size BufferPoolManager pool size for each tablespace.
   */
  TablespaceRegistry(std::string dir, bool init, size_t pool_size = DEFAULT_BUFFER_POOL_SIZE);
  ~TablespaceRegistry();

  TablespaceRegistry(const TablespaceRegistry &) = delete;
  TablespaceRegistry &operator=(const TablespaceRegistry &) = delete;

  /**
   * Acquire the BPM backing the table tablespace `tid`. When `fresh` is true
   * the file is created (overwriting an existing file of the same name).
   * Subsequent calls with the same `tid` return the cached BPM.
   */
  BufferPoolManager *AcquireTableSpace(table_id_t tid, bool fresh);

  /**
   * Acquire the BPM backing the index tablespace `iid`. When `fresh` is
   * true the file is created and pages 0..1 are pre-allocated so that
   * BPlusTree can use INDEX_ROOTS_PAGE_ID(=1) as a fixed location.
   */
  BufferPoolManager *AcquireIndexSpace(index_id_t iid, bool fresh);

  /** Tear down the BPM/DM for table `tid` and delete the backing file. */
  void ReleaseTableSpace(table_id_t tid);
  /** Tear down the BPM/DM for index `iid` and delete the backing file. */
  void ReleaseIndexSpace(index_id_t iid);

  /** Flush every cached BPM (catalog flush happens elsewhere). */
  void FlushAll();

  /** Inspect the on-disk layout, e.g. for tests. */
  std::vector<std::string> ListFiles() const;
  const std::string &GetDir() const { return dir_; }
  size_t TableSpaceCount() const { return tables_.size(); }
  size_t IndexSpaceCount() const { return indexes_.size(); }

 private:
  using Pair = std::pair<DiskManager *, BufferPoolManager *>;

  std::string TablePath(table_id_t tid) const;
  std::string IndexPath(index_id_t iid) const;

  Pair OpenFile(const std::string &path, bool fresh, int reserve_pages);

  std::string dir_;
  size_t pool_size_;
  std::unordered_map<table_id_t, Pair> tables_;
  std::unordered_map<index_id_t, Pair> indexes_;
};

#endif  // MINISQL_TABLESPACE_REGISTRY_H
