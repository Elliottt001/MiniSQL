#include "storage/tablespace_registry.h"

#include <filesystem>
#include <stdexcept>
#include <utility>

namespace fs = std::filesystem;

TablespaceRegistry::TablespaceRegistry(std::string dir, bool init, size_t pool_size)
    : dir_(std::move(dir)), pool_size_(pool_size) {
  fs::create_directories(dir_);
  if (init) {
    // Remove any pre-existing per-tablespace files to start from a clean
    // slate. Other files (e.g. catalog.db) are owned by the caller and
    // intentionally untouched.
    for (auto &entry : fs::directory_iterator(dir_)) {
      auto name = entry.path().filename().string();
      if (name.rfind("table_", 0) == 0 || name.rfind("index_", 0) == 0) {
        std::error_code ec;
        fs::remove(entry.path(), ec);
      }
    }
  }
}

TablespaceRegistry::~TablespaceRegistry() {
  for (auto &kv : tables_) {
    delete kv.second.second;
    delete kv.second.first;
  }
  for (auto &kv : indexes_) {
    delete kv.second.second;
    delete kv.second.first;
  }
}

std::string TablespaceRegistry::TablePath(table_id_t tid) const {
  return dir_ + "/table_" + std::to_string(tid) + ".db";
}

std::string TablespaceRegistry::IndexPath(index_id_t iid) const {
  return dir_ + "/index_" + std::to_string(iid) + ".db";
}

TablespaceRegistry::Pair TablespaceRegistry::OpenFile(const std::string &path, bool fresh, int reserve_pages) {
  if (fresh) {
    std::error_code ec;
    fs::remove(path, ec);
  }
  auto *dm = new DiskManager(path);
  auto *bpm = new BufferPoolManager(pool_size_, dm);
  if (fresh) {
    // Pre-allocate the reserved pages so later NewPage calls don't collide
    // with fixed-ID pages (e.g. INDEX_ROOTS_PAGE_ID = 1 for index files).
    for (int i = 0; i < reserve_pages; ++i) {
      page_id_t pid;
      Page *p = bpm->NewPage(pid);
      if (p == nullptr || pid != i) {
        throw std::logic_error("TablespaceRegistry: reserved page mismatch for " + path);
      }
      bpm->UnpinPage(pid, false);
    }
  }
  return {dm, bpm};
}

BufferPoolManager *TablespaceRegistry::AcquireTableSpace(table_id_t tid, bool fresh) {
  auto it = tables_.find(tid);
  if (it != tables_.end()) return it->second.second;
  auto pair = OpenFile(TablePath(tid), fresh, /*reserve_pages=*/0);
  tables_[tid] = pair;
  return pair.second;
}

BufferPoolManager *TablespaceRegistry::AcquireIndexSpace(index_id_t iid, bool fresh) {
  auto it = indexes_.find(iid);
  if (it != indexes_.end()) return it->second.second;
  auto pair = OpenFile(IndexPath(iid), fresh, /*reserve_pages=*/2);
  indexes_[iid] = pair;
  return pair.second;
}

void TablespaceRegistry::ReleaseTableSpace(table_id_t tid) {
  auto it = tables_.find(tid);
  if (it == tables_.end()) return;
  delete it->second.second;
  delete it->second.first;
  tables_.erase(it);
  std::error_code ec;
  fs::remove(TablePath(tid), ec);
}

void TablespaceRegistry::ReleaseIndexSpace(index_id_t iid) {
  auto it = indexes_.find(iid);
  if (it == indexes_.end()) return;
  delete it->second.second;
  delete it->second.first;
  indexes_.erase(it);
  std::error_code ec;
  fs::remove(IndexPath(iid), ec);
}

void TablespaceRegistry::FlushAll() {
  // The BPM destructor flushes its page table; this hook exists so callers
  // can request an explicit barrier in the future if needed.
}

std::vector<std::string> TablespaceRegistry::ListFiles() const {
  std::vector<std::string> out;
  if (!fs::exists(dir_)) return out;
  for (auto &entry : fs::directory_iterator(dir_)) {
    out.push_back(entry.path().filename().string());
  }
  return out;
}
