#include "record/row.h"

/**
 * Layout:
 *   | field_count (uint32) | null_bitmap (ceil(N/8) bytes) | non-null field bodies ... |
 * For empty row (no fields), return 0.
 * For a row with all null fields, only the header is written.
 */
uint32_t Row::SerializeTo(char *buf, Schema *schema) const {
  ASSERT(schema != nullptr, "Invalid schema before serialize.");
  ASSERT(schema->GetColumnCount() == fields_.size(), "Fields size do not match schema's column size.");
  if (fields_.empty()) {
    return 0;
  }
  char *start = buf;
  uint32_t field_count = static_cast<uint32_t>(fields_.size());
  MACH_WRITE_UINT32(buf, field_count);
  buf += sizeof(uint32_t);

  uint32_t bitmap_bytes = (field_count + 7) / 8;
  memset(buf, 0, bitmap_bytes);
  for (uint32_t i = 0; i < field_count; ++i) {
    if (fields_[i]->IsNull()) {
      buf[i / 8] |= static_cast<char>(1u << (i % 8));
    }
  }
  buf += bitmap_bytes;

  for (uint32_t i = 0; i < field_count; ++i) {
    if (!fields_[i]->IsNull()) {
      buf += fields_[i]->SerializeTo(buf);
    }
  }
  return static_cast<uint32_t>(buf - start);
}

uint32_t Row::DeserializeFrom(char *buf, Schema *schema) {
  ASSERT(schema != nullptr, "Invalid schema before serialize.");
  ASSERT(fields_.empty(), "Non empty field in row.");
  char *start = buf;
  uint32_t field_count = MACH_READ_UINT32(buf);
  buf += sizeof(uint32_t);
  ASSERT(field_count == schema->GetColumnCount(), "Field count mismatch in deserialize.");

  uint32_t bitmap_bytes = (field_count + 7) / 8;
  const char *bitmap = buf;
  buf += bitmap_bytes;

  fields_.reserve(field_count);
  for (uint32_t i = 0; i < field_count; ++i) {
    bool is_null = (bitmap[i / 8] & static_cast<char>(1u << (i % 8))) != 0;
    Field *f = nullptr;
    TypeId t = schema->GetColumn(i)->GetType();
    buf += Field::DeserializeFrom(buf, t, &f, is_null);
    fields_.push_back(f);
  }
  return static_cast<uint32_t>(buf - start);
}

uint32_t Row::GetSerializedSize(Schema *schema) const {
  ASSERT(schema != nullptr, "Invalid schema before serialize.");
  ASSERT(schema->GetColumnCount() == fields_.size(), "Fields size do not match schema's column size.");
  if (fields_.empty()) {
    return 0;
  }
  uint32_t field_count = static_cast<uint32_t>(fields_.size());
  uint32_t bitmap_bytes = (field_count + 7) / 8;
  uint32_t size = sizeof(uint32_t) + bitmap_bytes;
  for (uint32_t i = 0; i < field_count; ++i) {
    if (!fields_[i]->IsNull()) {
      size += fields_[i]->GetSerializedSize();
    }
  }
  return size;
}

void Row::GetKeyFromRow(const Schema *schema, const Schema *key_schema, Row &key_row) {
  auto columns = key_schema->GetColumns();
  std::vector<Field> fields;
  uint32_t idx;
  for (auto column : columns) {
    schema->GetColumnIndex(column->GetName(), idx);
    fields.emplace_back(*this->GetField(idx));
  }
  key_row = Row(fields);
}
