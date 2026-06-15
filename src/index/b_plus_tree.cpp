#include "index/b_plus_tree.h"

#include <string>

#include "glog/logging.h"
#include "index/basic_comparator.h"
#include "index/generic_key.h"
#include "page/index_roots_page.h"

BPlusTree::BPlusTree(index_id_t index_id, BufferPoolManager *buffer_pool_manager, const KeyManager &KM,
                     int leaf_max_size, int internal_max_size)
    : index_id_(index_id),
      buffer_pool_manager_(buffer_pool_manager),
      processor_(KM),
      leaf_max_size_(leaf_max_size),
      internal_max_size_(internal_max_size) {
  int key_size = processor_.GetKeySize();
  if (leaf_max_size_ == UNDEFINED_SIZE) {
    // Reserve one slot so a transient over-insert (size == max+1) still fits.
    leaf_max_size_ =
        (PAGE_SIZE - LEAF_PAGE_HEADER_SIZE) / (key_size + static_cast<int>(sizeof(RowId))) - 1;
  }
  if (internal_max_size_ == UNDEFINED_SIZE) {
    internal_max_size_ =
        (PAGE_SIZE - INTERNAL_PAGE_HEADER_SIZE) / (key_size + static_cast<int>(sizeof(page_id_t))) - 1;
  }
  // Restore the root from the IndexRootsPage if the index was persisted earlier.
  auto *roots_page =
      reinterpret_cast<IndexRootsPage *>(buffer_pool_manager_->FetchPage(INDEX_ROOTS_PAGE_ID)->GetData());
  page_id_t root_id = INVALID_PAGE_ID;
  if (roots_page->GetRootId(index_id_, &root_id)) {
    root_page_id_ = root_id;
  }
  buffer_pool_manager_->UnpinPage(INDEX_ROOTS_PAGE_ID, false);
}

void BPlusTree::Destroy(page_id_t current_page_id) {
  if (current_page_id == INVALID_PAGE_ID) {
    if (root_page_id_ == INVALID_PAGE_ID) return;
    Destroy(root_page_id_);
    // Remove root id from IndexRootsPage.
    auto *roots_page =
        reinterpret_cast<IndexRootsPage *>(buffer_pool_manager_->FetchPage(INDEX_ROOTS_PAGE_ID)->GetData());
    roots_page->Delete(index_id_);
    buffer_pool_manager_->UnpinPage(INDEX_ROOTS_PAGE_ID, true);
    root_page_id_ = INVALID_PAGE_ID;
    return;
  }
  auto *page = reinterpret_cast<BPlusTreePage *>(buffer_pool_manager_->FetchPage(current_page_id)->GetData());
  if (!page->IsLeafPage()) {
    auto *internal = reinterpret_cast<InternalPage *>(page);
    for (int i = 0; i < internal->GetSize(); ++i) {
      Destroy(internal->ValueAt(i));
    }
  }
  buffer_pool_manager_->UnpinPage(current_page_id, false);
  buffer_pool_manager_->DeletePage(current_page_id);
}

bool BPlusTree::IsEmpty() const {
  return root_page_id_ == INVALID_PAGE_ID;
}

/*****************************************************************************
 * SEARCH
 *****************************************************************************/
bool BPlusTree::GetValue(const GenericKey *key, std::vector<RowId> &result, Txn *transaction) {
  if (IsEmpty()) return false;
  Page *leaf_page = FindLeafPage(key, INVALID_PAGE_ID, false);
  if (leaf_page == nullptr) return false;
  auto *leaf = reinterpret_cast<LeafPage *>(leaf_page->GetData());
  RowId value;
  bool found = leaf->Lookup(key, value, processor_);
  if (found) result.push_back(value);
  buffer_pool_manager_->UnpinPage(leaf->GetPageId(), false);
  return found;
}

/*****************************************************************************
 * INSERTION
 *****************************************************************************/
bool BPlusTree::Insert(GenericKey *key, const RowId &value, Txn *transaction) {
  if (IsEmpty()) {
    StartNewTree(key, value);
    return true;
  }
  return InsertIntoLeaf(key, value, transaction);
}

void BPlusTree::StartNewTree(GenericKey *key, const RowId &value) {
  page_id_t new_page_id;
  Page *new_page = buffer_pool_manager_->NewPage(new_page_id);
  if (new_page == nullptr) {
    throw std::runtime_error("out of memory: cannot start new B+ tree");
  }
  auto *leaf = reinterpret_cast<LeafPage *>(new_page->GetData());
  leaf->Init(new_page_id, INVALID_PAGE_ID, processor_.GetKeySize(), leaf_max_size_);
  leaf->Insert(key, value, processor_);
  root_page_id_ = new_page_id;
  UpdateRootPageId(1);
  buffer_pool_manager_->UnpinPage(new_page_id, true);
}

bool BPlusTree::InsertIntoLeaf(GenericKey *key, const RowId &value, Txn *transaction) {
  Page *leaf_page = FindLeafPage(key, INVALID_PAGE_ID, false);
  auto *leaf = reinterpret_cast<LeafPage *>(leaf_page->GetData());
  int size_before = leaf->GetSize();
  int new_size = leaf->Insert(key, value, processor_);
  if (new_size == -1) {
    // duplicate
    buffer_pool_manager_->UnpinPage(leaf->GetPageId(), false);
    return false;
  }
  if (new_size <= leaf_max_size_) {
    buffer_pool_manager_->UnpinPage(leaf->GetPageId(), true);
    (void)size_before;
    return true;
  }
  // Need to split.
  LeafPage *new_leaf = Split(leaf, transaction);
  // The first key of the new leaf becomes the separator.
  GenericKey *separator = new_leaf->KeyAt(0);
  InsertIntoParent(leaf, separator, new_leaf, transaction);
  buffer_pool_manager_->UnpinPage(leaf->GetPageId(), true);
  buffer_pool_manager_->UnpinPage(new_leaf->GetPageId(), true);
  return true;
}

BPlusTreeInternalPage *BPlusTree::Split(InternalPage *node, Txn *transaction) {
  page_id_t new_id;
  Page *new_page = buffer_pool_manager_->NewPage(new_id);
  if (new_page == nullptr) {
    throw std::runtime_error("out of memory: cannot split internal page");
  }
  auto *new_internal = reinterpret_cast<InternalPage *>(new_page->GetData());
  new_internal->Init(new_id, node->GetParentPageId(), processor_.GetKeySize(), internal_max_size_);
  node->MoveHalfTo(new_internal, buffer_pool_manager_);
  return new_internal;
}

BPlusTreeLeafPage *BPlusTree::Split(LeafPage *node, Txn *transaction) {
  page_id_t new_id;
  Page *new_page = buffer_pool_manager_->NewPage(new_id);
  if (new_page == nullptr) {
    throw std::runtime_error("out of memory: cannot split leaf page");
  }
  auto *new_leaf = reinterpret_cast<LeafPage *>(new_page->GetData());
  new_leaf->Init(new_id, node->GetParentPageId(), processor_.GetKeySize(), leaf_max_size_);
  node->MoveHalfTo(new_leaf);
  // Maintain leaf next-pointer chain.
  new_leaf->SetNextPageId(node->GetNextPageId());
  node->SetNextPageId(new_id);
  return new_leaf;
}

void BPlusTree::InsertIntoParent(BPlusTreePage *old_node, GenericKey *key, BPlusTreePage *new_node, Txn *transaction) {
  if (old_node->IsRootPage()) {
    page_id_t new_root_id;
    Page *new_root_page = buffer_pool_manager_->NewPage(new_root_id);
    if (new_root_page == nullptr) {
      throw std::runtime_error("out of memory: cannot create new root");
    }
    auto *new_root = reinterpret_cast<InternalPage *>(new_root_page->GetData());
    new_root->Init(new_root_id, INVALID_PAGE_ID, processor_.GetKeySize(), internal_max_size_);
    new_root->PopulateNewRoot(old_node->GetPageId(), key, new_node->GetPageId());
    old_node->SetParentPageId(new_root_id);
    new_node->SetParentPageId(new_root_id);
    root_page_id_ = new_root_id;
    UpdateRootPageId(0);
    buffer_pool_manager_->UnpinPage(new_root_id, true);
    return;
  }
  page_id_t parent_id = old_node->GetParentPageId();
  Page *parent_page = buffer_pool_manager_->FetchPage(parent_id);
  auto *parent = reinterpret_cast<InternalPage *>(parent_page->GetData());
  parent->InsertNodeAfter(old_node->GetPageId(), key, new_node->GetPageId());
  if (parent->GetSize() > internal_max_size_) {
    InternalPage *new_parent = Split(parent, transaction);
    GenericKey *sep_key = new_parent->KeyAt(0);
    InsertIntoParent(parent, sep_key, new_parent, transaction);
    buffer_pool_manager_->UnpinPage(new_parent->GetPageId(), true);
  }
  buffer_pool_manager_->UnpinPage(parent_id, true);
}

/*****************************************************************************
 * REMOVE
 *****************************************************************************/
void BPlusTree::Remove(const GenericKey *key, Txn *transaction) {
  if (IsEmpty()) return;
  Page *leaf_page = FindLeafPage(key, INVALID_PAGE_ID, false);
  auto *leaf = reinterpret_cast<LeafPage *>(leaf_page->GetData());
  int size_before = leaf->GetSize();
  int size_after = leaf->RemoveAndDeleteRecord(key, processor_);
  if (size_after == size_before) {
    // key not present
    buffer_pool_manager_->UnpinPage(leaf->GetPageId(), false);
    return;
  }
  bool should_delete = CoalesceOrRedistribute(leaf, transaction);
  page_id_t leaf_id = leaf->GetPageId();
  buffer_pool_manager_->UnpinPage(leaf_id, true);
  if (should_delete) {
    buffer_pool_manager_->DeletePage(leaf_id);
  }
}

template <typename N>
bool BPlusTree::CoalesceOrRedistribute(N *&node, Txn *transaction) {
  if (node->IsRootPage()) {
    return AdjustRoot(node);
  }
  if (node->GetSize() >= node->GetMinSize()) {
    return false;
  }
  // Find sibling.
  page_id_t parent_id = node->GetParentPageId();
  Page *parent_page = buffer_pool_manager_->FetchPage(parent_id);
  auto *parent = reinterpret_cast<InternalPage *>(parent_page->GetData());
  int index = parent->ValueIndex(node->GetPageId());
  int neighbor_index = (index == 0) ? 1 : index - 1;
  page_id_t neighbor_id = parent->ValueAt(neighbor_index);
  Page *neighbor_page = buffer_pool_manager_->FetchPage(neighbor_id);
  auto *neighbor = reinterpret_cast<N *>(neighbor_page->GetData());

  bool delete_node = false;
  if (neighbor->GetSize() + node->GetSize() > node->GetMaxSize()) {
    Redistribute(neighbor, node, index);
    buffer_pool_manager_->UnpinPage(neighbor_id, true);
    buffer_pool_manager_->UnpinPage(parent_id, true);
    return false;
  }
  // Coalesce. Convention: merge `node` into its left neighbor when index > 0;
  // when index == 0, merge the right neighbor into `node` (still pass neighbor
  // and node to Coalesce with their roles indicated by `index`).
  delete_node = Coalesce(neighbor, node, parent, index, transaction);

  page_id_t parent_unpin_id = parent_id;
  bool parent_dirty = true;
  if (delete_node) {
    // Caller will delete `node`. We don't need to delete neighbor.
    buffer_pool_manager_->UnpinPage(neighbor_id, true);
  } else {
    // `neighbor` was merged into `node` (only happens when index == 0).
    // The neighbor page can be deleted.
    buffer_pool_manager_->UnpinPage(neighbor_id, true);
    buffer_pool_manager_->DeletePage(neighbor_id);
  }

  // If parent now under-fills, recurse.
  bool parent_should_delete = false;
  if (parent->GetSize() < parent->GetMinSize()) {
    InternalPage *parent_ref = parent;
    parent_should_delete = CoalesceOrRedistribute(parent_ref, transaction);
  }
  buffer_pool_manager_->UnpinPage(parent_unpin_id, parent_dirty);
  if (parent_should_delete) {
    buffer_pool_manager_->DeletePage(parent_unpin_id);
  }
  return delete_node;
}

bool BPlusTree::Coalesce(LeafPage *&neighbor_node, LeafPage *&node, InternalPage *&parent, int index,
                         Txn *transaction) {
  // If node is the leftmost child (index == 0), swap roles so we always merge
  // the right sibling into the left.
  if (index == 0) {
    // neighbor is right sibling of node; merge neighbor INTO node.
    neighbor_node->MoveAllTo(node);
    // Remove parent's entry for neighbor (slot 1).
    parent->Remove(1);
    return false;  // do not delete `node` (it is the survivor)
  }
  // node is to the right of neighbor; merge node into neighbor.
  node->MoveAllTo(neighbor_node);
  parent->Remove(index);
  return true;  // delete `node`
}

bool BPlusTree::Coalesce(InternalPage *&neighbor_node, InternalPage *&node, InternalPage *&parent, int index,
                         Txn *transaction) {
  if (index == 0) {
    GenericKey *middle_key = parent->KeyAt(1);
    neighbor_node->MoveAllTo(node, middle_key, buffer_pool_manager_);
    parent->Remove(1);
    return false;
  }
  GenericKey *middle_key = parent->KeyAt(index);
  node->MoveAllTo(neighbor_node, middle_key, buffer_pool_manager_);
  parent->Remove(index);
  return true;
}

void BPlusTree::Redistribute(LeafPage *neighbor_node, LeafPage *node, int index) {
  page_id_t parent_id = node->GetParentPageId();
  Page *parent_page = buffer_pool_manager_->FetchPage(parent_id);
  auto *parent = reinterpret_cast<InternalPage *>(parent_page->GetData());
  if (index == 0) {
    // neighbor is right sibling; take its first.
    neighbor_node->MoveFirstToEndOf(node);
    // Update parent's separator to neighbor's new first key.
    parent->SetKeyAt(1, neighbor_node->KeyAt(0));
  } else {
    // neighbor is left sibling; take its last.
    neighbor_node->MoveLastToFrontOf(node);
    parent->SetKeyAt(index, node->KeyAt(0));
  }
  buffer_pool_manager_->UnpinPage(parent_id, true);
}

void BPlusTree::Redistribute(InternalPage *neighbor_node, InternalPage *node, int index) {
  page_id_t parent_id = node->GetParentPageId();
  Page *parent_page = buffer_pool_manager_->FetchPage(parent_id);
  auto *parent = reinterpret_cast<InternalPage *>(parent_page->GetData());
  if (index == 0) {
    // neighbor is right sibling: take its first entry.
    GenericKey *middle_key = parent->KeyAt(1);
    neighbor_node->MoveFirstToEndOf(node, middle_key, buffer_pool_manager_);
    // After the move, the new separator becomes neighbor's previous KeyAt(1)
    // -- but MoveFirstToEndOf already shifted entries, so the new first
    // separator on `neighbor_node` is its KeyAt(1).
    parent->SetKeyAt(1, neighbor_node->KeyAt(1));
  } else {
    // neighbor is left sibling: take its last entry.
    GenericKey *middle_key = parent->KeyAt(index);
    neighbor_node->MoveLastToFrontOf(node, middle_key, buffer_pool_manager_);
    // The moved key becomes the new separator in the parent.
    parent->SetKeyAt(index, node->KeyAt(1));
  }
  buffer_pool_manager_->UnpinPage(parent_id, true);
}

bool BPlusTree::AdjustRoot(BPlusTreePage *old_root_node) {
  if (!old_root_node->IsLeafPage() && old_root_node->GetSize() == 1) {
    // Case 1: internal root with only one child. Promote that child.
    auto *root_internal = reinterpret_cast<InternalPage *>(old_root_node);
    page_id_t new_root_id = root_internal->RemoveAndReturnOnlyChild();
    Page *child_page = buffer_pool_manager_->FetchPage(new_root_id);
    auto *child = reinterpret_cast<BPlusTreePage *>(child_page->GetData());
    child->SetParentPageId(INVALID_PAGE_ID);
    buffer_pool_manager_->UnpinPage(new_root_id, true);
    root_page_id_ = new_root_id;
    UpdateRootPageId(0);
    return true;  // delete old root
  }
  if (old_root_node->IsLeafPage() && old_root_node->GetSize() == 0) {
    // Case 2: tree is empty.
    root_page_id_ = INVALID_PAGE_ID;
    UpdateRootPageId(0);
    return true;
  }
  return false;
}

/*****************************************************************************
 * INDEX ITERATOR
 *****************************************************************************/
IndexIterator BPlusTree::Begin() {
  if (IsEmpty()) return End();
  Page *leaf_page = FindLeafPage(nullptr, root_page_id_, true);
  auto *leaf = reinterpret_cast<LeafPage *>(leaf_page->GetData());
  page_id_t leaf_id = leaf->GetPageId();
  // Unpin before constructing iterator (iterator will fetch again).
  buffer_pool_manager_->UnpinPage(leaf_id, false);
  return IndexIterator(leaf_id, buffer_pool_manager_, 0);
}

IndexIterator BPlusTree::Begin(const GenericKey *key) {
  if (IsEmpty()) return End();
  Page *leaf_page = FindLeafPage(key, INVALID_PAGE_ID, false);
  auto *leaf = reinterpret_cast<LeafPage *>(leaf_page->GetData());
  int idx = leaf->KeyIndex(key, processor_);
  page_id_t leaf_id = leaf->GetPageId();
  page_id_t next_id = leaf->GetNextPageId();
  buffer_pool_manager_->UnpinPage(leaf_id, false);
  if (idx >= leaf->GetSize()) {
    // key larger than every key in this leaf; advance to next leaf if present.
    if (next_id == INVALID_PAGE_ID) return End();
    return IndexIterator(next_id, buffer_pool_manager_, 0);
  }
  return IndexIterator(leaf_id, buffer_pool_manager_, idx);
}

IndexIterator BPlusTree::End() {
  return IndexIterator(INVALID_PAGE_ID, buffer_pool_manager_, 0);
}

/*****************************************************************************
 * UTILITIES AND DEBUG
 *****************************************************************************/
/*
 * Find leaf page containing particular key. If leftMost is true, follow the
 * leftmost child of every internal page. The returned Page is pinned.
 */
Page *BPlusTree::FindLeafPage(const GenericKey *key, page_id_t page_id, bool leftMost) {
  if (root_page_id_ == INVALID_PAGE_ID) return nullptr;
  page_id_t cur_id = (page_id == INVALID_PAGE_ID) ? root_page_id_ : page_id;
  Page *cur_page = buffer_pool_manager_->FetchPage(cur_id);
  auto *cur = reinterpret_cast<BPlusTreePage *>(cur_page->GetData());
  while (!cur->IsLeafPage()) {
    auto *internal = reinterpret_cast<InternalPage *>(cur);
    page_id_t child_id = leftMost ? internal->ValueAt(0) : internal->Lookup(key, processor_);
    buffer_pool_manager_->UnpinPage(cur_id, false);
    cur_id = child_id;
    cur_page = buffer_pool_manager_->FetchPage(cur_id);
    cur = reinterpret_cast<BPlusTreePage *>(cur_page->GetData());
  }
  return cur_page;
}

void BPlusTree::UpdateRootPageId(int insert_record) {
  auto *roots_page =
      reinterpret_cast<IndexRootsPage *>(buffer_pool_manager_->FetchPage(INDEX_ROOTS_PAGE_ID)->GetData());
  if (insert_record == 1) {
    roots_page->Insert(index_id_, root_page_id_);
  } else {
    if (root_page_id_ == INVALID_PAGE_ID) {
      roots_page->Delete(index_id_);
    } else if (!roots_page->Update(index_id_, root_page_id_)) {
      roots_page->Insert(index_id_, root_page_id_);
    }
  }
  buffer_pool_manager_->UnpinPage(INDEX_ROOTS_PAGE_ID, true);
}

/**
 * This method is used for debug only, You don't need to modify
 */
void BPlusTree::ToGraph(BPlusTreePage *page, BufferPoolManager *bpm, std::ofstream &out, Schema *schema) const {
  std::string leaf_prefix("LEAF_");
  std::string internal_prefix("INT_");
  if (page->IsLeafPage()) {
    auto *leaf = reinterpret_cast<LeafPage *>(page);
    // Print node name
    out << leaf_prefix << leaf->GetPageId();
    // Print node properties
    out << "[shape=plain color=green ";
    // Print data of the node
    out << "label=<<TABLE BORDER=\"0\" CELLBORDER=\"1\" CELLSPACING=\"0\" CELLPADDING=\"4\">\n";
    // Print data
    out << "<TR><TD COLSPAN=\"" << leaf->GetSize() << "\">P=" << leaf->GetPageId()
        << ",Parent=" << leaf->GetParentPageId() << "</TD></TR>\n";
    out << "<TR><TD COLSPAN=\"" << leaf->GetSize() << "\">"
        << "max_size=" << leaf->GetMaxSize() << ",min_size=" << leaf->GetMinSize() << ",size=" << leaf->GetSize()
        << "</TD></TR>\n";
    out << "<TR>";
    for (int i = 0; i < leaf->GetSize(); i++) {
      Row ans;
      processor_.DeserializeToKey(leaf->KeyAt(i), ans, schema);
      out << "<TD>" << ans.GetField(0)->toString() << "</TD>\n";
    }
    out << "</TR>";
    // Print table end
    out << "</TABLE>>];\n";
    // Print Leaf node link if there is a next page
    if (leaf->GetNextPageId() != INVALID_PAGE_ID) {
      out << leaf_prefix << leaf->GetPageId() << " -> " << leaf_prefix << leaf->GetNextPageId() << ";\n";
      out << "{rank=same " << leaf_prefix << leaf->GetPageId() << " " << leaf_prefix << leaf->GetNextPageId() << "};\n";
    }

    // Print parent links if there is a parent
    if (leaf->GetParentPageId() != INVALID_PAGE_ID) {
      out << internal_prefix << leaf->GetParentPageId() << ":p" << leaf->GetPageId() << " -> " << leaf_prefix
          << leaf->GetPageId() << ";\n";
    }
  } else {
    auto *inner = reinterpret_cast<InternalPage *>(page);
    // Print node name
    out << internal_prefix << inner->GetPageId();
    // Print node properties
    out << "[shape=plain color=pink ";  // why not?
    // Print data of the node
    out << "label=<<TABLE BORDER=\"0\" CELLBORDER=\"1\" CELLSPACING=\"0\" CELLPADDING=\"4\">\n";
    // Print data
    out << "<TR><TD COLSPAN=\"" << inner->GetSize() << "\">P=" << inner->GetPageId()
        << ",Parent=" << inner->GetParentPageId() << "</TD></TR>\n";
    out << "<TR><TD COLSPAN=\"" << inner->GetSize() << "\">"
        << "max_size=" << inner->GetMaxSize() << ",min_size=" << inner->GetMinSize() << ",size=" << inner->GetSize()
        << "</TD></TR>\n";
    out << "<TR>";
    for (int i = 0; i < inner->GetSize(); i++) {
      out << "<TD PORT=\"p" << inner->ValueAt(i) << "\">";
      if (i > 0) {
        Row ans;
        processor_.DeserializeToKey(inner->KeyAt(i), ans, schema);
        out << ans.GetField(0)->toString();
      } else {
        out << " ";
      }
      out << "</TD>\n";
    }
    out << "</TR>";
    // Print table end
    out << "</TABLE>>];\n";
    // Print Parent link
    if (inner->GetParentPageId() != INVALID_PAGE_ID) {
      out << internal_prefix << inner->GetParentPageId() << ":p" << inner->GetPageId() << " -> " << internal_prefix
          << inner->GetPageId() << ";\n";
    }
    // Print leaves
    for (int i = 0; i < inner->GetSize(); i++) {
      auto child_page = reinterpret_cast<BPlusTreePage *>(bpm->FetchPage(inner->ValueAt(i))->GetData());
      ToGraph(child_page, bpm, out, schema);
      if (i > 0) {
        auto sibling_page = reinterpret_cast<BPlusTreePage *>(bpm->FetchPage(inner->ValueAt(i - 1))->GetData());
        if (!sibling_page->IsLeafPage() && !child_page->IsLeafPage()) {
          out << "{rank=same " << internal_prefix << sibling_page->GetPageId() << " " << internal_prefix
              << child_page->GetPageId() << "};\n";
        }
        bpm->UnpinPage(sibling_page->GetPageId(), false);
      }
    }
  }
  bpm->UnpinPage(page->GetPageId(), false);
}

/**
 * This function is for debug only, you don't need to modify
 */
void BPlusTree::ToString(BPlusTreePage *page, BufferPoolManager *bpm) const {
  if (page->IsLeafPage()) {
    auto *leaf = reinterpret_cast<LeafPage *>(page);
    std::cout << "Leaf Page: " << leaf->GetPageId() << " parent: " << leaf->GetParentPageId()
              << " next: " << leaf->GetNextPageId() << std::endl;
    for (int i = 0; i < leaf->GetSize(); i++) {
      std::cout << leaf->KeyAt(i) << ",";
    }
    std::cout << std::endl;
    std::cout << std::endl;
  } else {
    auto *internal = reinterpret_cast<InternalPage *>(page);
    std::cout << "Internal Page: " << internal->GetPageId() << " parent: " << internal->GetParentPageId() << std::endl;
    for (int i = 0; i < internal->GetSize(); i++) {
      std::cout << internal->KeyAt(i) << ": " << internal->ValueAt(i) << ",";
    }
    std::cout << std::endl;
    std::cout << std::endl;
    for (int i = 0; i < internal->GetSize(); i++) {
      ToString(reinterpret_cast<BPlusTreePage *>(bpm->FetchPage(internal->ValueAt(i))->GetData()), bpm);
      bpm->UnpinPage(internal->ValueAt(i), false);
    }
  }
}

bool BPlusTree::Check() {
  bool all_unpinned = buffer_pool_manager_->CheckAllUnpinned();
  if (!all_unpinned) {
    LOG(ERROR) << "problem in page unpin" << endl;
  }
  return all_unpinned;
}
