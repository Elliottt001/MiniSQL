#ifndef MINISQL_RECOVERY_MANAGER_H
#define MINISQL_RECOVERY_MANAGER_H

#include <map>
#include <unordered_map>
#include <vector>

#include "recovery/log_rec.h"

using KvDatabase = std::unordered_map<KeyType, ValType>;
using ATT = std::unordered_map<txn_id_t, lsn_t>;

struct CheckPoint {
    lsn_t checkpoint_lsn_{INVALID_LSN};
    ATT active_txns_{};
    KvDatabase persist_data_{};

    inline void AddActiveTxn(txn_id_t txn_id, lsn_t last_lsn) { active_txns_[txn_id] = last_lsn; }

    inline void AddData(KeyType key, ValType val) { persist_data_.emplace(std::move(key), val); }
};

class RecoveryManager {
public:
    void Init(CheckPoint &last_checkpoint) {
        persist_lsn_ = last_checkpoint.checkpoint_lsn_;
        active_txns_ = last_checkpoint.active_txns_;
        data_ = last_checkpoint.persist_data_;
    }

    /**
     * Walk forward from the checkpoint LSN, re-applying inserts/deletes/updates.
     * Begin/Commit maintain the active txn set. An Abort log triggers a chain
     * rollback for that txn here so its effects are reverted within Redo.
     */
    void RedoPhase() {
        for (auto &kv : log_recs_) {
            if (kv.first < persist_lsn_) continue;
            const auto &rec = kv.second;
            switch (rec->type_) {
                case LogRecType::kBegin:
                    active_txns_[rec->txn_id_] = rec->lsn_;
                    break;
                case LogRecType::kInsert:
                    data_[rec->key1_] = rec->val1_;
                    active_txns_[rec->txn_id_] = rec->lsn_;
                    break;
                case LogRecType::kDelete:
                    data_.erase(rec->key1_);
                    active_txns_[rec->txn_id_] = rec->lsn_;
                    break;
                case LogRecType::kUpdate:
                    if (rec->key1_ != rec->key2_) {
                        data_.erase(rec->key1_);
                    }
                    data_[rec->key2_] = rec->val2_;
                    active_txns_[rec->txn_id_] = rec->lsn_;
                    break;
                case LogRecType::kCommit:
                    active_txns_.erase(rec->txn_id_);
                    break;
                case LogRecType::kAbort:
                    Rollback(rec->prev_lsn_);
                    active_txns_.erase(rec->txn_id_);
                    break;
                default:
                    break;
            }
        }
    }

    /**
     * Whatever remains in active_txns_ after redo is a loser — roll each one
     * back along its prev_lsn_ chain.
     */
    void UndoPhase() {
        for (const auto &kv : active_txns_) {
            Rollback(kv.second);
        }
        active_txns_.clear();
    }

    // used for test only
    void AppendLogRec(LogRecPtr log_rec) { log_recs_.emplace(log_rec->lsn_, log_rec); }

    // used for test only
    inline KvDatabase &GetDatabase() { return data_; }

private:
    void Rollback(lsn_t start_lsn) {
        lsn_t cur = start_lsn;
        while (cur != INVALID_LSN) {
            auto it = log_recs_.find(cur);
            if (it == log_recs_.end()) break;
            const auto &rec = it->second;
            switch (rec->type_) {
                case LogRecType::kInsert:
                    data_.erase(rec->key1_);
                    break;
                case LogRecType::kDelete:
                    data_[rec->key1_] = rec->val1_;
                    break;
                case LogRecType::kUpdate:
                    if (rec->key1_ != rec->key2_) {
                        data_.erase(rec->key2_);
                    }
                    data_[rec->key1_] = rec->val1_;
                    break;
                default:
                    break;
            }
            cur = rec->prev_lsn_;
        }
    }

private:
    std::map<lsn_t, LogRecPtr> log_recs_{};
    lsn_t persist_lsn_{INVALID_LSN};
    ATT active_txns_{};
    KvDatabase data_{};  // all data in database
};

#endif  // MINISQL_RECOVERY_MANAGER_H
