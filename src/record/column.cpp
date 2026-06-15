#include "record/column.h"

#include "glog/logging.h"

Column::Column(std::string column_name, TypeId type, uint32_t index, bool nullable, bool unique)
    : name_(std::move(column_name)), type_(type), table_ind_(index), nullable_(nullable), unique_(unique) {
  ASSERT(type != TypeId::kTypeChar, "Wrong constructor for CHAR type.");
  switch (type) {
    case TypeId::kTypeInt:
      len_ = sizeof(int32_t);
      break;
    case TypeId::kTypeFloat:
      len_ = sizeof(float_t);
      break;
    default:
      ASSERT(false, "Unsupported column type.");
  }
}

Column::Column(std::string column_name, TypeId type, uint32_t length, uint32_t index, bool nullable, bool unique)
    : name_(std::move(column_name)),
      type_(type),
      len_(length),
      table_ind_(index),
      nullable_(nullable),
      unique_(unique) {
  ASSERT(type == TypeId::kTypeChar, "Wrong constructor for non-VARCHAR type.");
}

Column::Column(const Column *other)
    : name_(other->name_),
      type_(other->type_),
      len_(other->len_),
      table_ind_(other->table_ind_),
      nullable_(other->nullable_),
      unique_(other->unique_) {}

/**
 * Serialized layout:
 *   | magic(4) | name_len(4) | name(name_len) | type(4) | len(4) |
 *   | table_ind(4) | nullable(1) | unique(1) |
 */
uint32_t Column::SerializeTo(char *buf) const {
  char *start = buf;
  MACH_WRITE_UINT32(buf, COLUMN_MAGIC_NUM);
  buf += sizeof(uint32_t);
  uint32_t name_len = static_cast<uint32_t>(name_.length());
  MACH_WRITE_UINT32(buf, name_len);
  buf += sizeof(uint32_t);
  memcpy(buf, name_.c_str(), name_len);
  buf += name_len;
  MACH_WRITE_TO(TypeId, buf, type_);
  buf += sizeof(TypeId);
  MACH_WRITE_UINT32(buf, len_);
  buf += sizeof(uint32_t);
  MACH_WRITE_UINT32(buf, table_ind_);
  buf += sizeof(uint32_t);
  MACH_WRITE_TO(bool, buf, nullable_);
  buf += sizeof(bool);
  MACH_WRITE_TO(bool, buf, unique_);
  buf += sizeof(bool);
  return static_cast<uint32_t>(buf - start);
}

uint32_t Column::GetSerializedSize() const {
  return sizeof(uint32_t)            // magic
         + sizeof(uint32_t)          // name_len
         + static_cast<uint32_t>(name_.length())  // name
         + sizeof(TypeId)            // type
         + sizeof(uint32_t)          // len_
         + sizeof(uint32_t)          // table_ind
         + sizeof(bool)              // nullable
         + sizeof(bool);             // unique
}

uint32_t Column::DeserializeFrom(char *buf, Column *&column) {
  char *start = buf;
  uint32_t magic = MACH_READ_UINT32(buf);
  ASSERT(magic == COLUMN_MAGIC_NUM, "Column magic number mismatch.");
  (void)magic;
  buf += sizeof(uint32_t);
  uint32_t name_len = MACH_READ_UINT32(buf);
  buf += sizeof(uint32_t);
  std::string col_name(buf, name_len);
  buf += name_len;
  TypeId type = MACH_READ_FROM(TypeId, buf);
  buf += sizeof(TypeId);
  uint32_t col_len = MACH_READ_UINT32(buf);
  buf += sizeof(uint32_t);
  uint32_t table_ind = MACH_READ_UINT32(buf);
  buf += sizeof(uint32_t);
  bool nullable = MACH_READ_FROM(bool, buf);
  buf += sizeof(bool);
  bool unique = MACH_READ_FROM(bool, buf);
  buf += sizeof(bool);

  if (type == TypeId::kTypeChar) {
    column = new Column(col_name, type, col_len, table_ind, nullable, unique);
  } else {
    column = new Column(col_name, type, table_ind, nullable, unique);
  }
  return static_cast<uint32_t>(buf - start);
}
