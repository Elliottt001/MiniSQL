#include "record/schema.h"

/**
 * Serialized layout:
 *   | magic(4) | column_count(4) | column_0 | column_1 | ... |
 */
uint32_t Schema::SerializeTo(char *buf) const {
  char *start = buf;
  MACH_WRITE_UINT32(buf, SCHEMA_MAGIC_NUM);
  buf += sizeof(uint32_t);
  uint32_t col_count = static_cast<uint32_t>(columns_.size());
  MACH_WRITE_UINT32(buf, col_count);
  buf += sizeof(uint32_t);
  for (auto *col : columns_) {
    buf += col->SerializeTo(buf);
  }
  return static_cast<uint32_t>(buf - start);
}

uint32_t Schema::GetSerializedSize() const {
  uint32_t size = sizeof(uint32_t) * 2;  // magic + count
  for (auto *col : columns_) {
    size += col->GetSerializedSize();
  }
  return size;
}

uint32_t Schema::DeserializeFrom(char *buf, Schema *&schema) {
  char *start = buf;
  uint32_t magic = MACH_READ_UINT32(buf);
  ASSERT(magic == SCHEMA_MAGIC_NUM, "Schema magic number mismatch.");
  (void)magic;
  buf += sizeof(uint32_t);
  uint32_t col_count = MACH_READ_UINT32(buf);
  buf += sizeof(uint32_t);
  std::vector<Column *> cols;
  cols.reserve(col_count);
  for (uint32_t i = 0; i < col_count; ++i) {
    Column *col = nullptr;
    buf += Column::DeserializeFrom(buf, col);
    cols.push_back(col);
  }
  schema = new Schema(cols, true);
  return static_cast<uint32_t>(buf - start);
}
