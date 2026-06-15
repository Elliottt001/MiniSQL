#include "concurrency/lock_manager.h"

#include <algorithm>
#include <chrono>
#include <functional>
#include <iostream>
#include <set>

#include "common/rowid.h"
#include "concurrency/txn.h"
#include "concurrency/txn_manager.h"

void LockManager::SetTxnMgr(TxnManager *txn_mgr) { txn_mgr_ = txn_mgr; }

bool LockManager::LockShared(Txn *txn, const RowId &rid) {
  if (txn->GetState() == TxnState::kAborted) {
    return false;
  }
  if (txn->GetIsolationLevel() == IsolationLevel::kReadUncommitted) {
    txn->SetState(TxnState::kAborted);
    throw TxnAbortException(txn->GetTxnId(), AbortReason::kLockSharedOnReadUncommitted);
  }
  std::unique_lock<std::mutex> lock(latch_);
  if (txn->GetState() == TxnState::kShrinking) {
    txn->SetState(TxnState::kAborted);
    throw TxnAbortException(txn->GetTxnId(), AbortReason::kLockOnShrinking);
  }
  LockRequestQueue &queue = lock_table_[rid];
  queue.EmplaceLockRequest(txn->GetTxnId(), LockMode::kShared);

  while (queue.is_writing_) {
    for (auto &req : queue.req_list_) {
      if (req.granted_ == LockMode::kExclusive && req.txn_id_ != txn->GetTxnId()) {
        AddEdge(txn->GetTxnId(), req.txn_id_);
      }
    }
    queue.cv_.wait(lock);
    if (txn->GetState() == TxnState::kAborted) {
      auto it = queue.req_list_iter_map_.find(txn->GetTxnId());
      if (it != queue.req_list_iter_map_.end()) {
        queue.EraseLockRequest(txn->GetTxnId());
      }
      queue.cv_.notify_all();
      throw TxnAbortException(txn->GetTxnId(), AbortReason::kDeadlock);
    }
  }

  auto iter = queue.GetLockRequestIter(txn->GetTxnId());
  iter->granted_ = LockMode::kShared;
  queue.sharing_cnt_++;
  txn->GetSharedLockSet().insert(rid);
  return true;
}

bool LockManager::LockExclusive(Txn *txn, const RowId &rid) {
  if (txn->GetState() == TxnState::kAborted) {
    return false;
  }
  std::unique_lock<std::mutex> lock(latch_);
  if (txn->GetState() == TxnState::kShrinking) {
    txn->SetState(TxnState::kAborted);
    throw TxnAbortException(txn->GetTxnId(), AbortReason::kLockOnShrinking);
  }
  LockRequestQueue &queue = lock_table_[rid];
  queue.EmplaceLockRequest(txn->GetTxnId(), LockMode::kExclusive);

  while (queue.is_writing_ || queue.sharing_cnt_ > 0) {
    for (auto &req : queue.req_list_) {
      if (req.granted_ != LockMode::kNone && req.txn_id_ != txn->GetTxnId()) {
        AddEdge(txn->GetTxnId(), req.txn_id_);
      }
    }
    queue.cv_.wait(lock);
    if (txn->GetState() == TxnState::kAborted) {
      auto it = queue.req_list_iter_map_.find(txn->GetTxnId());
      if (it != queue.req_list_iter_map_.end()) {
        queue.EraseLockRequest(txn->GetTxnId());
      }
      queue.cv_.notify_all();
      throw TxnAbortException(txn->GetTxnId(), AbortReason::kDeadlock);
    }
  }

  auto iter = queue.GetLockRequestIter(txn->GetTxnId());
  iter->granted_ = LockMode::kExclusive;
  queue.is_writing_ = true;
  txn->GetExclusiveLockSet().insert(rid);
  return true;
}

bool LockManager::LockUpgrade(Txn *txn, const RowId &rid) {
  if (txn->GetState() == TxnState::kAborted) {
    return false;
  }
  std::unique_lock<std::mutex> lock(latch_);
  if (txn->GetState() == TxnState::kShrinking) {
    txn->SetState(TxnState::kAborted);
    throw TxnAbortException(txn->GetTxnId(), AbortReason::kLockOnShrinking);
  }
  LockRequestQueue &queue = lock_table_[rid];
  if (queue.is_upgrading_) {
    txn->SetState(TxnState::kAborted);
    throw TxnAbortException(txn->GetTxnId(), AbortReason::kUpgradeConflict);
  }
  queue.is_upgrading_ = true;
  auto iter = queue.GetLockRequestIter(txn->GetTxnId());
  iter->lock_mode_ = LockMode::kExclusive;

  // Wait until this txn is the only holder of a shared lock and no writer.
  while (queue.is_writing_ || queue.sharing_cnt_ > 1) {
    for (auto &req : queue.req_list_) {
      if (req.granted_ != LockMode::kNone && req.txn_id_ != txn->GetTxnId()) {
        AddEdge(txn->GetTxnId(), req.txn_id_);
      }
    }
    queue.cv_.wait(lock);
    if (txn->GetState() == TxnState::kAborted) {
      queue.is_upgrading_ = false;
      auto it = queue.req_list_iter_map_.find(txn->GetTxnId());
      if (it != queue.req_list_iter_map_.end()) {
        // External Unlock has not yet removed our request.
        queue.sharing_cnt_--;
        queue.EraseLockRequest(txn->GetTxnId());
        txn->GetSharedLockSet().erase(rid);
      }
      queue.cv_.notify_all();
      throw TxnAbortException(txn->GetTxnId(), AbortReason::kDeadlock);
    }
  }

  iter->granted_ = LockMode::kExclusive;
  queue.sharing_cnt_--;
  queue.is_writing_ = true;
  queue.is_upgrading_ = false;
  txn->GetSharedLockSet().erase(rid);
  txn->GetExclusiveLockSet().insert(rid);
  return true;
}

bool LockManager::Unlock(Txn *txn, const RowId &rid) {
  std::unique_lock<std::mutex> lock(latch_);
  auto tbl_it = lock_table_.find(rid);
  if (tbl_it == lock_table_.end()) {
    return false;
  }
  LockRequestQueue &queue = tbl_it->second;
  auto iter_it = queue.req_list_iter_map_.find(txn->GetTxnId());
  if (iter_it == queue.req_list_iter_map_.end()) {
    return false;
  }
  auto req_iter = iter_it->second;
  LockMode granted = req_iter->granted_;

  if (granted == LockMode::kShared) {
    txn->GetSharedLockSet().erase(rid);
    if (queue.sharing_cnt_ > 0) queue.sharing_cnt_--;
  } else if (granted == LockMode::kExclusive) {
    txn->GetExclusiveLockSet().erase(rid);
    queue.is_writing_ = false;
  }
  queue.EraseLockRequest(txn->GetTxnId());

  // 2PL transition: under RepeatedRead any unlock moves us into the shrinking phase.
  if (txn->GetState() == TxnState::kGrowing &&
      txn->GetIsolationLevel() == IsolationLevel::kRepeatedRead) {
    txn->SetState(TxnState::kShrinking);
  }

  queue.cv_.notify_all();
  return true;
}

void LockManager::LockPrepare(Txn *txn, const RowId &rid) {}

void LockManager::CheckAbort(Txn *txn, LockManager::LockRequestQueue &req_queue) {}

void LockManager::AddEdge(txn_id_t t1, txn_id_t t2) {
  if (t1 == t2) return;
  waits_for_[t1].insert(t2);
}

void LockManager::RemoveEdge(txn_id_t t1, txn_id_t t2) {
  auto it = waits_for_.find(t1);
  if (it == waits_for_.end()) return;
  it->second.erase(t2);
  if (it->second.empty()) waits_for_.erase(it);
}

bool LockManager::HasCycle(txn_id_t &newest_tid_in_cycle) {
  std::set<txn_id_t> all_nodes;
  for (auto &kv : waits_for_) {
    all_nodes.insert(kv.first);
    for (auto t : kv.second) all_nodes.insert(t);
  }

  std::unordered_set<txn_id_t> visited;
  std::unordered_set<txn_id_t> on_path;
  std::vector<txn_id_t> path_stack;

  std::function<bool(txn_id_t)> dfs = [&](txn_id_t node) -> bool {
    visited.insert(node);
    on_path.insert(node);
    path_stack.push_back(node);

    auto it = waits_for_.find(node);
    if (it != waits_for_.end()) {
      std::vector<txn_id_t> neighbors(it->second.begin(), it->second.end());
      std::sort(neighbors.begin(), neighbors.end());
      for (txn_id_t nb : neighbors) {
        if (on_path.count(nb)) {
          // Back edge → cycle. Newest = highest txn_id along the cycle.
          txn_id_t newest = nb;
          bool in_cycle = false;
          for (txn_id_t n : path_stack) {
            if (n == nb) in_cycle = true;
            if (in_cycle && n > newest) newest = n;
          }
          newest_tid_in_cycle = newest;
          return true;
        }
        if (!visited.count(nb)) {
          if (dfs(nb)) return true;
        }
      }
    }
    on_path.erase(node);
    path_stack.pop_back();
    return false;
  };

  for (txn_id_t start : all_nodes) {
    if (visited.count(start)) continue;
    on_path.clear();
    path_stack.clear();
    if (dfs(start)) return true;
  }
  return false;
}

void LockManager::DeleteNode(txn_id_t txn_id) {
  waits_for_.erase(txn_id);

  auto *txn = txn_mgr_->GetTransaction(txn_id);
  if (txn == nullptr) {
    // Also strip any incoming edges referencing this node.
    for (auto &kv : waits_for_) {
      kv.second.erase(txn_id);
    }
    return;
  }

  for (const auto &row_id : txn->GetSharedLockSet()) {
    for (const auto &lock_req : lock_table_[row_id].req_list_) {
      if (lock_req.granted_ == LockMode::kNone) {
        RemoveEdge(lock_req.txn_id_, txn_id);
      }
    }
  }

  for (const auto &row_id : txn->GetExclusiveLockSet()) {
    for (const auto &lock_req : lock_table_[row_id].req_list_) {
      if (lock_req.granted_ == LockMode::kNone) {
        RemoveEdge(lock_req.txn_id_, txn_id);
      }
    }
  }
}

void LockManager::RunCycleDetection() {
  while (enable_cycle_detection_) {
    std::this_thread::sleep_for(cycle_detection_interval_);
    {
      std::unique_lock<std::mutex> lock(latch_);
      // Rebuild waits-for graph from the current state of the lock table.
      waits_for_.clear();
      for (auto &kv : lock_table_) {
        auto &q = kv.second;
        std::vector<txn_id_t> granted;
        std::vector<txn_id_t> waiting;
        for (auto &req : q.req_list_) {
          if (req.granted_ != LockMode::kNone) {
            granted.push_back(req.txn_id_);
          } else {
            waiting.push_back(req.txn_id_);
          }
        }
        // A waiter going for upgrade is granted but also waiting; in our model
        // upgrade requests already have granted_ set, so this is fine.
        for (auto w : waiting) {
          for (auto g : granted) {
            if (w != g) waits_for_[w].insert(g);
          }
        }
      }

      txn_id_t victim;
      while (HasCycle(victim)) {
        auto *vtxn = txn_mgr_->GetTransaction(victim);
        if (vtxn != nullptr) {
          vtxn->SetState(TxnState::kAborted);
        }
        DeleteNode(victim);
        for (auto &kv : lock_table_) {
          kv.second.cv_.notify_all();
        }
      }
    }
  }
}

std::vector<std::pair<txn_id_t, txn_id_t>> LockManager::GetEdgeList() {
  std::vector<std::pair<txn_id_t, txn_id_t>> result;
  for (auto &kv : waits_for_) {
    for (auto t : kv.second) {
      result.emplace_back(kv.first, t);
    }
  }
  return result;
}
