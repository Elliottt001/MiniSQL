#ifndef MINISQL_LOG_REC_H
#define MINISQL_LOG_REC_H

#include <memory>
#include <string>
#include <unordered_map>
#include <utility>

#include "common/config.h"
#include "common/rowid.h"
#include "record/row.h"

enum class LogRecType {
    kInvalid,
    kInsert,
    kDelete,
    kUpdate,
    kBegin,
    kCommit,
    kAbort,
};

// used for testing only
using KeyType = std::string;
using ValType = int32_t;

/**
 * Log record. For the testing harness in test/recovery/* we use a single struct
 * carrying enough fields to describe insert/delete/update/begin/commit/abort.
 * Field semantics by type:
 *   kInsert : key1_=ins_key, val1_=ins_val
 *   kDelete : key1_=del_key, val1_=del_val
 *   kUpdate : key1_=old_key, val1_=old_val (pre-image),
 *             key2_=new_key, val2_=new_val (post-image)
 *   kBegin/kCommit/kAbort : only txn_id_
 */
struct LogRec {
    LogRec() = default;

    LogRecType type_{LogRecType::kInvalid};
    lsn_t lsn_{INVALID_LSN};
    lsn_t prev_lsn_{INVALID_LSN};
    txn_id_t txn_id_{INVALID_TXN_ID};
    KeyType key1_{};
    KeyType key2_{};
    ValType val1_{0};
    ValType val2_{0};

    /* used for testing only */
    static std::unordered_map<txn_id_t, lsn_t> prev_lsn_map_;
    static lsn_t next_lsn_;
};

std::unordered_map<txn_id_t, lsn_t> inline LogRec::prev_lsn_map_ = {};
lsn_t inline LogRec::next_lsn_ = 0;

typedef std::shared_ptr<LogRec> LogRecPtr;

namespace log_rec_detail {
inline lsn_t FetchPrevLsn(txn_id_t txn_id) {
    auto it = LogRec::prev_lsn_map_.find(txn_id);
    return it == LogRec::prev_lsn_map_.end() ? INVALID_LSN : it->second;
}
inline lsn_t AllocLsnAndChain(LogRecPtr &rec, txn_id_t txn_id, lsn_t prev_lsn) {
    rec->txn_id_ = txn_id;
    rec->prev_lsn_ = prev_lsn;
    rec->lsn_ = LogRec::next_lsn_++;
    LogRec::prev_lsn_map_[txn_id] = rec->lsn_;
    return rec->lsn_;
}
}  // namespace log_rec_detail

static LogRecPtr CreateInsertLog(txn_id_t txn_id, KeyType ins_key, ValType ins_val) {
    auto rec = std::make_shared<LogRec>();
    rec->type_ = LogRecType::kInsert;
    rec->key1_ = std::move(ins_key);
    rec->val1_ = ins_val;
    log_rec_detail::AllocLsnAndChain(rec, txn_id, log_rec_detail::FetchPrevLsn(txn_id));
    return rec;
}

static LogRecPtr CreateDeleteLog(txn_id_t txn_id, KeyType del_key, ValType del_val) {
    auto rec = std::make_shared<LogRec>();
    rec->type_ = LogRecType::kDelete;
    rec->key1_ = std::move(del_key);
    rec->val1_ = del_val;
    log_rec_detail::AllocLsnAndChain(rec, txn_id, log_rec_detail::FetchPrevLsn(txn_id));
    return rec;
}

static LogRecPtr CreateUpdateLog(txn_id_t txn_id, KeyType old_key, ValType old_val, KeyType new_key, ValType new_val) {
    auto rec = std::make_shared<LogRec>();
    rec->type_ = LogRecType::kUpdate;
    rec->key1_ = std::move(old_key);
    rec->val1_ = old_val;
    rec->key2_ = std::move(new_key);
    rec->val2_ = new_val;
    log_rec_detail::AllocLsnAndChain(rec, txn_id, log_rec_detail::FetchPrevLsn(txn_id));
    return rec;
}

static LogRecPtr CreateBeginLog(txn_id_t txn_id) {
    auto rec = std::make_shared<LogRec>();
    rec->type_ = LogRecType::kBegin;
    // A Begin log starts a fresh chain regardless of any stale map entry.
    log_rec_detail::AllocLsnAndChain(rec, txn_id, INVALID_LSN);
    return rec;
}

static LogRecPtr CreateCommitLog(txn_id_t txn_id) {
    auto rec = std::make_shared<LogRec>();
    rec->type_ = LogRecType::kCommit;
    log_rec_detail::AllocLsnAndChain(rec, txn_id, log_rec_detail::FetchPrevLsn(txn_id));
    return rec;
}

static LogRecPtr CreateAbortLog(txn_id_t txn_id) {
    auto rec = std::make_shared<LogRec>();
    rec->type_ = LogRecType::kAbort;
    log_rec_detail::AllocLsnAndChain(rec, txn_id, log_rec_detail::FetchPrevLsn(txn_id));
    return rec;
}

#endif  // MINISQL_LOG_REC_H
