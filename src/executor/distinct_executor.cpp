#include "executor/executors/distinct_executor.h"

#include <sstream>

DistinctExecutor::DistinctExecutor(ExecuteContext *exec_ctx, const DistinctPlanNode *plan,
                                   std::unique_ptr<AbstractExecutor> child)
    : AbstractExecutor(exec_ctx), plan_(plan), child_(std::move(child)) {}

void DistinctExecutor::Init() {
  child_->Init();
  seen_.clear();
}

static std::string EncodeField(const Field &f) {
  std::ostringstream os;
  os << static_cast<int>(f.GetTypeId()) << '|';
  if (f.IsNull()) {
    os << "<null>";
    return os.str();
  }
  switch (f.GetTypeId()) {
    case kTypeChar:
      // Length-prefix encoded so embedded separators do not collide.
      os << f.GetLength() << ':';
      os.write(f.GetData(), f.GetLength());
      break;
    default:
      // Int/float: toString() gives a unique textual representation that is
      // safe to use as a hash-table key.
      os << const_cast<Field &>(f).toString();
      break;
  }
  return os.str();
}

bool DistinctExecutor::Next(Row *row, RowId *rid) {
  Row r;
  RowId rrid;
  while (child_->Next(&r, &rrid)) {
    std::string key;
    for (const auto &k : plan_->GetKeys()) {
      key.append(EncodeField(k->Evaluate(&r)));
      key.push_back('#');
    }
    if (seen_.insert(key).second) {
      *row = r;
      *rid = rrid;
      return true;
    }
  }
  return false;
}
