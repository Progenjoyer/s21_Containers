#ifndef SRC_CONTAINERS_TREE_H_
#define SRC_CONTAINERS_TREE_H_

#include <algorithm>
#include <initializer_list>
#include <limits>
#include <string>
#include <utility>

namespace s21 {
template <typename K, typename M>
class rbtree {
 public:
  // iterators classes
  class TreeIterator;
  class TreeConstIterator;

  enum Uniq { UNQ_YES, UNQ_NO };

  // type aliases
  using key_type = K;
  using mapped_type = M;
  using iterator = TreeIterator;
  using const_iterator = TreeConstIterator;
  using value_type = std::pair<K, M>;
  using size_type = std::size_t;

 private:
  struct Node;
  enum Colors { cRED, cBLACK };

  Node *root_{};
  Node *fict_elem_{};
  size_type size_{};
  Uniq uniq_{};

 public:
  // constructors and destructor
  rbtree(Uniq uniq = UNQ_YES);
  rbtree(const value_type &pair, Uniq uniq = UNQ_YES);
  rbtree(std::initializer_list<value_type> const &items, Uniq uniq = UNQ_YES);
  rbtree(const rbtree &t);
  rbtree(rbtree &&t);
  rbtree &operator=(rbtree &&t) noexcept;
  rbtree &operator=(const rbtree &t);
  ~rbtree();

  // iterators methods
  iterator begin() const;
  iterator end() const;
  const_iterator cbegin() const;
  const_iterator cend() const;

  // tree methods
  iterator find(const key_type &key) const;
  iterator insert(const value_type &pair);
  void erase(const key_type &key);
  size_type size() const;
  size_type max_size() const;
  void merge(rbtree &other);
  void clear();
  std::string representation() const;

  template <typename... Args>
  std::pair<iterator, bool> insert_many(Args &&...args);

 private:
  // create, insert and remove nodes
  Node *create_Node(const value_type &pair, Node *&node,
                    Node *parent = nullptr);
  void insert_Node(Node *insert, Node *&node, Node *parent = nullptr);
  Node *get_Node_and_del_from_tree(Node *node);
  void clean_tree(Node *&node);
  void delete_links(Node *node);
  void copy_tree(Node *node);

  // rbtree balancing functions
  void balancing(Node *node);
  void two_black_list_error_corrective(Node *&node);
  void rotate_left(Node *old_root);
  void rotate_right(Node *old_root);
  void swap_colors(Node *node);

  // find methods
  Node *find_Node(Node *node, const key_type &key) const;
  static Node *find_max(Node *node);
  static Node *find_min(Node *node);

  // delete Nodes
  Node *delete_2_child(Node *&node);
  Node *delete_1_child(Node *&node, Node *&child);
  void delete_black_0_child(Node *&node);

  // delete cases - deleting black Node without children
  void delcase01(Node *&node);
  void delcase02(Node *&node);
  void delcase03(Node *&node);
  void delcase04(Node *&node);
  void delcase05(Node *&node);
  void delcase06(Node *&node);
  void delcase07(Node *&node);

  // Print
  std::string print_Nodes(const Node *node, int offset = 0,
                          bool last_node = true) const;
};

// struct Node of the rbtree.
template <typename K, typename M>
struct rbtree<K, M>::Node {
 public:
  value_type *pair;
  Colors color;
  Node *parent;
  Node *left{};
  Node *right{};

  Node(const value_type &pair_, Colors color_ = cRED, Node *parent_ = 0)
      : pair{new value_type{pair_}}, color{color_}, parent{parent_} {}

  ~Node() { delete pair; }
};

// iterator class for the rbtree
template <typename K, typename M>
class rbtree<K, M>::TreeIterator {
 public:
  TreeIterator() = default;
  TreeIterator(Node *node, Node *root, Node *fict_elem);
  TreeIterator(const iterator &other);

  iterator &operator=(const iterator &other);
  iterator &operator--();
  iterator &operator++();
  iterator operator--(int);
  iterator operator++(int);
  iterator operator+(size_type shift) const;
  iterator operator-(size_type shift) const;
  void operator+=(size_type shift);
  void operator-=(size_type shift);
  bool operator==(iterator other) const;
  bool operator!=(iterator other) const;
  std::pair<const key_type, mapped_type &> operator*();

  operator const_iterator() const {
    return const_iterator{ptr_, first_, last_};
  }

 protected:
  Node *ptr_{};
  Node *first_{};
  Node *last_{};
};

// const iterator class for the rb tree - accessor iterator
template <typename K, typename M>
class rbtree<K, M>::TreeConstIterator {
 public:
  TreeConstIterator() = default;
  TreeConstIterator(Node *node, Node *root, Node *fict_elem);
  TreeConstIterator(const const_iterator &other);

  const_iterator &operator=(const const_iterator &other);
  const_iterator &operator--();
  const_iterator &operator++();
  const_iterator operator--(int);
  const_iterator operator++(int);
  const_iterator operator+(size_type shift) const;
  const_iterator operator-(size_type shift) const;
  void operator+=(size_type shift);
  void operator-=(size_type shift);
  bool operator==(const_iterator other) const;
  bool operator!=(const_iterator other) const;
  const value_type operator*() const;
  iterator convert_to_iterator() const;

 protected:
  Node *ptr_{};
  Node *first_{};
  Node *last_{};
};

// rbtree definitions
// ===========================================================

// constructors
// -----------------------------------------------------------------
template <typename K, typename M>
rbtree<K, M>::rbtree(Uniq uniq) : uniq_{uniq} {}

template <typename K, typename M>
rbtree<K, M>::rbtree(const value_type &pair, Uniq uniq) : uniq_{uniq} {
  fict_elem_ = new Node{value_type{}};
  insert(pair);
}

template <typename K, typename M>
rbtree<K, M>::rbtree(std::initializer_list<value_type> const &items, Uniq uniq)
    : uniq_{uniq} {
  fict_elem_ = new Node{value_type{}};

  for (auto pair : items) {
    insert(pair);
  }
}

template <typename K, typename M>
rbtree<K, M>::rbtree(const rbtree &t) : uniq_{t.uniq_} {
  fict_elem_ = new Node{value_type{}};

  copy_tree(t.root_);
}

template <typename K, typename M>
rbtree<K, M>::rbtree(rbtree &&t)
    : root_{std::exchange(t.root_, nullptr)},
      fict_elem_{std::exchange(t.fict_elem_, nullptr)},
      size_{std::exchange(t.size_, 0)},
      uniq_{t.uniq_} {}

// destructor
template <typename K, typename M>
rbtree<K, M>::~rbtree() {
  if (root_) {
    clean_tree(root_);
  }

  if (fict_elem_) {
    delete fict_elem_;
  }
}

// assignment operators ---------------------------------------------------
template <typename K, typename M>
rbtree<K, M> &rbtree<K, M>::operator=(rbtree &&t) noexcept {
  if (this != &t) {
    clean_tree(root_);
    delete fict_elem_;

    new (this) rbtree{std::move(t)};
  }

  return *this;
}

template <typename K, typename M>
rbtree<K, M> &rbtree<K, M>::operator=(const rbtree &t) {
  if (this != &t) {
    clean_tree(root_);
    delete fict_elem_;

    new (this) rbtree{t};
  }

  return *this;
}

// rbtree iterators methods -----------------------------------------
template <typename K, typename M>
auto rbtree<K, M>::begin() const -> iterator {
  return iterator(find_min(root_), root_, fict_elem_);
}

template <typename K, typename M>
auto rbtree<K, M>::end() const -> iterator {
  return iterator(fict_elem_, root_, find_max(root_));
}

template <typename K, typename M>
auto rbtree<K, M>::cbegin() const -> const_iterator {
  return const_iterator(find_min(root_), root_, fict_elem_);
}

template <typename K, typename M>
auto rbtree<K, M>::cend() const -> const_iterator {
  return const_iterator(fict_elem_, root_, find_max(root_));
}

// rbtree others methods --------------------------------------------
template <typename K, typename M>
auto rbtree<K, M>::find(const key_type &key) const -> iterator {
  Node *find = find_Node(root_, key);

  return (find) ? iterator{find, root_, fict_elem_} : end();
}

template <typename K, typename M>
auto rbtree<K, M>::insert(const value_type &pair) -> iterator {
  if (uniq_ == UNQ_YES && find_Node(root_, pair.first)) {
    return end();
  }

  if (!fict_elem_) {
    fict_elem_ = new Node(value_type{});
  }

  Node *node_pos = create_Node(pair, root_);

  return iterator{node_pos, root_, fict_elem_};
}

template <typename K, typename M>
void rbtree<K, M>::erase(const key_type &key) {
  Node *node = find_Node(root_, key);

  if (node) {
    delete get_Node_and_del_from_tree(node);

    if (!size_) {
      root_ = nullptr;
    }
  }
}

template <typename K, typename M>
auto rbtree<K, M>::size() const -> size_type {
  return size_;
}

template <typename K, typename M>
auto rbtree<K, M>::max_size() const -> size_type {
  return std::numeric_limits<size_type>::max() / sizeof(Node) / 2;
}

template <typename K, typename M>
void rbtree<K, M>::merge(rbtree &other) {
  if (uniq_ == UNQ_YES) {
    auto itr = other.begin();

    while (itr != other.end()) {
      if (!find_Node(root_, (*itr).first)) {
        Node *node = other.get_Node_and_del_from_tree(
            find_Node(other.root_, (*itr).first));
        if (node == other.root_) {
          other.root_ = nullptr;
          delete other.fict_elem_;
          other.fict_elem_ = nullptr;
          itr = other.end();
        } else {
          itr = other.begin();
        }
        insert_Node(node, root_);
      } else {
        ++itr;
      }
    }
  } else {
    while (other.size_) {
      insert_Node(other.get_Node_and_del_from_tree(find_min(other.root_)),
                  root_);
    }
    other.root_ = nullptr;
    delete other.fict_elem_;
    other.fict_elem_ = nullptr;
  }
}

// clear tree - deleting all nodes
template <typename K, typename M>
void rbtree<K, M>::clear() {
  if (root_) {
    clean_tree(root_);
  }

  if (fict_elem_) {
    delete fict_elem_;
    fict_elem_ = nullptr;
  }
}

// print rbtree
template <typename K, typename M>
std::string rbtree<K, M>::representation() const {
  return print_Nodes(root_);
}

// insert_many - additional function
template <typename K, typename M>
template <typename... Args>
auto rbtree<K, M>::insert_many(Args &&...args) -> std::pair<iterator, bool> {
  Node *new_node = new Node(value_type(std::forward<Args>(args)...));

  if (uniq_ == UNQ_YES && find_Node(root_, new_node->pair->first)) {
    delete new_node;
    return {end(), false};
  }

  if (!fict_elem_) {
    fict_elem_ = new Node(value_type{});
  }

  insert_Node(new_node, root_);

  return {iterator(new_node, root_, fict_elem_), true};
}

// create, add and remove Nodes
// --------------------------------------------------
template <typename K, typename M>
auto rbtree<K, M>::create_Node(const value_type &pair, Node *&node,
                               Node *parent) -> Node * {
  Node *result_node = root_;

  if (!node) {
    node = new Node(pair, cRED, parent);
    result_node = node;
    ++size_;

    if (node->parent && node->parent->color == cRED) {
      balancing(node);
    }
  } else {
    if (pair.first < node->pair->first) {
      result_node = create_Node(pair, node->left, node);
    } else {
      result_node = create_Node(pair, node->right, node);
    }
  }

  if (root_) {
    root_->color = cBLACK;
  }

  return result_node;
}

template <typename K, typename M>
void rbtree<K, M>::insert_Node(Node *insert, Node *&node, Node *parent) {
  if (!node) {
    insert->color = cRED;
    insert->parent = parent;
    insert->left = insert->right = nullptr;

    ++size_;
    node = insert;

    if (node->parent && node->parent->color == cRED) {
      balancing(node);
    }
  } else {
    if (insert->pair->first < node->pair->first) {
      insert_Node(insert, node->left, node);
    } else {
      insert_Node(insert, node->right, node);
    }
  }

  if (root_) {
    root_->color = cBLACK;
  }
}

template <typename K, typename M>
auto rbtree<K, M>::get_Node_and_del_from_tree(Node *node) -> Node * {
  if (!node) {
    return nullptr;
  }

  Node *node_ptr{node};

  if (node->color == cRED) {
    if (!node->left && !node->right) {
      delete_links(node);
    } else if (node->left && node->right) {
      node_ptr = delete_2_child(node);
    }
  } else {
    if (!node->left && !node->right) {
      delete_black_0_child(node);
    } else if (!node->left && node->right) {
      node_ptr = delete_1_child(node, node->right);
    } else if (node->left && !node->right) {
      node_ptr = delete_1_child(node, node->left);
    } else {
      node_ptr = delete_2_child(node);
    }
  }

  --size_;

  return node_ptr;
}

// deleting all nodes in tree
template <typename K, typename M>
void rbtree<K, M>::clean_tree(Node *&node) {
  if (node) {
    clean_tree(node->left);
    clean_tree(node->right);

    delete node;
    node = nullptr;
    --size_;
  }
}

template <typename K, typename M>
void rbtree<K, M>::delete_links(Node *node) {
  if (node->parent) {
    if (node->parent->left == node) {
      node->parent->left = nullptr;
    } else {
      node->parent->right = nullptr;
    }
  }
}

template <typename K, typename M>
void rbtree<K, M>::copy_tree(Node *node) {
  if (node) {
    insert(*node->pair);
    copy_tree(node->left);
    copy_tree(node->right);
  }
}

// Balancing rbtree functions
// ----------------------------------------------------

// balancing the tree after inserting a new node.
template <typename K, typename M>
void rbtree<K, M>::balancing(Node *node) {
  while (node->parent && node->parent->color == cRED) {
    Node *parent = node->parent;
    Node *grandparent = parent->parent;
    Node *uncle =
        (parent == grandparent->left) ? grandparent->right : grandparent->left;

    if (uncle && uncle->color == cRED) {
      parent->color = cBLACK;
      uncle->color = cBLACK;
      grandparent->color = cRED;
      node = grandparent;
    } else {
      if (node == parent->right && parent == grandparent->left) {
        rotate_left(parent);
        node = parent;
        parent = node->parent;
      } else if (node == parent->left && parent == grandparent->right) {
        rotate_right(parent);
        node = parent;
        parent = node->parent;
      }

      parent->color = cBLACK;
      grandparent->color = cRED;

      if (parent == grandparent->left) {
        rotate_right(grandparent);
      } else {
        rotate_left(grandparent);
      }
    }
  }
}

template <typename K, typename M>
void rbtree<K, M>::two_black_list_error_corrective(Node *&node) {
  if (node == root_) {
    return;
  }

  Node *parent = node->parent;
  Node *brother = (parent->left == node) ? parent->right : parent->left;

  if (brother->color == cRED) {
    parent->color = cRED;
    brother->color = cBLACK;
    if (brother == parent->left) {
      rotate_right(parent);
    } else {
      rotate_left(parent);
    }
    two_black_list_error_corrective(node);
  } else {
    if ((brother->left && brother->left->color == cBLACK) &&
        (brother->right && brother->right->color == cBLACK)) {
      brother->color = cRED;
      if (parent->color == cBLACK) {
        two_black_list_error_corrective(parent);
      } else {
        parent->color = cBLACK;
      }
    } else {
      if (brother == parent->left) {
        if (brother->left && brother->left->color == cRED) {
          brother->left->color = std::exchange(brother->color, parent->color);
          rotate_right(parent);
        } else {
          if (brother->right && brother->right->color == cRED) {
            brother->right->color = parent->color;
            rotate_left(brother);
            rotate_right(parent);
          }
        }
      } else {
        if (brother->right && brother->right->color == cRED) {
          brother->right->color = std::exchange(brother->color, parent->color);
          rotate_left(parent);
        } else {
          if (brother->left && brother->left->color == cRED) {
            brother->left->color = parent->color;
            rotate_right(brother);
            rotate_left(parent);
          }
        }
      }
      parent->color = cBLACK;
    }
  }
}

template <typename K, typename M>
void rbtree<K, M>::rotate_left(Node *old_root) {
  Node *new_root = old_root->right;

  if (new_root->left) {
    new_root->left->parent = old_root;
  }

  old_root->right = new_root->left;
  new_root->left = old_root;

  if (!old_root->parent) {
    root_ = new_root;
  } else if (old_root == old_root->parent->left) {
    old_root->parent->left = new_root;
  } else {
    old_root->parent->right = new_root;
  }

  new_root->parent = std::exchange(old_root->parent, new_root);
}

template <typename K, typename M>
void rbtree<K, M>::rotate_right(Node *old_root) {
  Node *new_root = old_root->left;

  if (new_root->right) {
    new_root->right->parent = old_root;
  }

  old_root->left = new_root->right;
  new_root->right = old_root;

  if (!old_root->parent) {
    root_ = new_root;
  } else if (old_root == old_root->parent->left) {
    old_root->parent->left = new_root;
  } else {
    old_root->parent->right = new_root;
  }

  new_root->parent = std::exchange(old_root->parent, new_root);
}

// Swaps the colors of node and its children.
template <typename K, typename M>
void rbtree<K, M>::swap_colors(Node *node) {
  if (node == nullptr || node->left == nullptr || node->right == nullptr) {
    return;
  }

  if (node->left->color == cRED && node->right->color == cRED) {
    node->left->color = node->right->color = cBLACK;
    node->color = cRED;

    if (node->parent && node->parent != root_) {
      swap_colors(node->parent);
    }
  }

  if (root_) {
    root_->color = cBLACK;
  }
}

// find functions ---------------------------------------------------------
template <typename K, typename M>
auto rbtree<K, M>::find_Node(Node *node, const key_type &key) const -> Node * {
  if (!node) {
    return nullptr;
  }

  if (node->pair->first > key) {
    return find_Node(node->left, key);
  } else if (node->pair->first < key) {
    return find_Node(node->right, key);
  } else {
    return node;
  }
}

template <typename K, typename M>
auto rbtree<K, M>::find_max(Node *node) -> Node * {
  while (node && node->right) {
    node = node->right;
  }

  return node;
}

template <typename K, typename M>
auto rbtree<K, M>::find_min(Node *node) -> Node * {
  while (node && node->left) {
    node = node->left;
  }

  return node;
}

// Deleting cases -----------------------------------------------------

template <typename K, typename M>
auto rbtree<K, M>::delete_2_child(Node *&node) -> Node * {
  Node *swap = find_max(node->left);
  Node *node_ptr{swap};

  if (!(swap && !(swap->left && swap->right))) {
    swap = find_min(node->right);
  }

  value_type swap_2{*swap->pair};

  delete swap->pair;
  swap->pair = new value_type{*node->pair};
  delete node->pair;
  node->pair = new value_type{swap_2};

  if (!swap->left && !swap->right) {
    if (swap->color == cRED) {
      delete_links(swap);
    } else {
      delete_black_0_child(swap);
    }
  } else if (!swap->left && swap->right) {
    node_ptr = delete_1_child(swap, swap->right);
  } else if (swap->left && !swap->right) {
    node_ptr = delete_1_child(swap, swap->left);
  }

  return node_ptr;
}

template <typename K, typename M>
auto rbtree<K, M>::delete_1_child(Node *&node, Node *&child) -> Node * {
  Node *child_ptr = child;

  value_type node_copy{*node->pair};

  delete node->pair;
  node->pair = new value_type{*child->pair};
  delete child->pair;
  child->pair = new value_type{node_copy};

  child = nullptr;

  return child_ptr;
}

template <typename K, typename M>
void rbtree<K, M>::delete_black_0_child(Node *&node) {
  if (!node->parent) {
    return;
  }

  Node *parent = node->parent;
  Node *brother = (parent->left == node) ? parent->right : parent->left;
  bool is_left = (parent->left == node) ? true : false;

  if (brother && parent->color == cRED && brother->color == cBLACK) {
    if (!brother->left && !brother->right) {
      std::swap(brother->color, parent->color);
      delete_links(node);
    } else if ((is_left && brother->right && brother->right->color == cRED) ||
               (!is_left && brother->left && brother->left->color == cRED)) {
      delcase01(node);
    } else if ((is_left && brother->left && brother->left->color == cRED) ||
               (!is_left && brother->right && brother->right->color == cRED)) {
      delcase02(node);
    }
  } else if (brother && parent->color == cBLACK && brother->color == cBLACK) {
    if (!brother->left && !brother->right) {
      delcase05(node);
    } else if ((is_left && !brother->right && brother->left) ||
               (!is_left && !brother->left && brother->right)) {
      delcase06(node);
    } else {
      delcase07(node);
    }
  } else if (brother && node->parent->color == cBLACK &&
             brother->color == cRED) {
    if ((is_left && brother->left && brother->left->color == cBLACK) ||
        (!is_left && brother->right && brother->right->color == cBLACK)) {
      Node *grgrson = (is_left) ? brother->left->right : brother->right->left;
      if (grgrson && grgrson->color == cRED) {
        delcase04(node);
      } else {
        delcase03(node);
      }
    }
  }
}

// Deleting cases - deleting black Node without children
// ------------------------

// node has a red parent and a black brother with a red left child.
template <typename K, typename M>
void rbtree<K, M>::delcase01(Node *&node) {
  Node *parent = node->parent;
  Node *brother = (parent->left == node) ? parent->right : parent->left;
  bool is_left = (parent->left == node) ? true : false;

  delete_links(node);
  //(is_left) ? rotate_left(brother->parent) : rotate_right(brother->parent);
  if (is_left) {
    rotate_left(brother->parent);
  } else {
    rotate_right(brother->parent);
  }
  swap_colors(brother);
}

// node has a red parent and a black brother with a red right child.
template <typename K, typename M>
void rbtree<K, M>::delcase02(Node *&node) {
  Node *parent = node->parent;
  Node *brother = (parent->left == node) ? parent->right : parent->left;
  bool is_left = (parent->left == node) ? true : false;

  delete_links(node);
  if (is_left) {
    rotate_right(brother);
  } else {
    rotate_left(brother);
  }
  std::swap(brother->color, brother->parent->color);
  if (is_left) {
    rotate_left(parent);
  } else {
    rotate_right(parent);
  }
  swap_colors(parent->parent);
}

// node has a black parent and a red brother with a black right child.
template <typename K, typename M>
void rbtree<K, M>::delcase03(Node *&node) {
  Node *parent = node->parent;
  bool is_left = (parent->left == node) ? true : false;
  Node *brother = (parent->left == node) ? parent->right : parent->left;
  Node *grandson = (is_left) ? brother->left : brother->right;

  std::swap(brother->color, grandson->color);
  delete_links(node);
  if (is_left) {
    rotate_left(parent);
  } else {
    rotate_right(parent);
  }
}

// node has a black parent and a red brother with a black right child and a red
// left child.
template <typename K, typename M>
void rbtree<K, M>::delcase04(Node *&node) {
  Node *parent = node->parent;
  Node *brother = (parent->left == node) ? parent->right : parent->left;

  delete_links(node);
  rotate_left(brother->parent);
  std::swap(brother->color, parent->color);
  rotate_left(parent);
  swap_colors(parent->parent);
}

// node has a black parent and a black brother with no children.
template <typename K, typename M>
void rbtree<K, M>::delcase05(Node *&node) {
  Node *parent = node->parent;
  Node *brother = (parent->left == node) ? parent->right : parent->left;

  brother->color = cRED;
  delete_links(node);

  if (parent->color == cBLACK) {
    two_black_list_error_corrective(parent);
  } else {
    parent->color = cBLACK;
  }
}

// node has a black parent and a black brother with a red right grandchild.
template <typename K, typename M>
void rbtree<K, M>::delcase06(Node *&node) {
  Node *parent = node->parent;
  Node *brother = (parent->left == node) ? parent->right : parent->left;
  bool is_left = (parent->left == node) ? true : false;

  delete_links(node);
  (is_left) ? rotate_right(brother) : rotate_left(brother);
  std::swap(brother->color, brother->parent->color);
  (is_left) ? rotate_left(parent) : rotate_right(parent);
  brother->color = cBLACK;
}

// node has a black parent and a black brother with a red left child or all
// grandchildren.
template <typename K, typename M>
void rbtree<K, M>::delcase07(Node *&node) {
  Node *parent = node->parent;
  bool is_left = (parent->left == node) ? true : false;

  delete_links(node);
  if (is_left) {
    rotate_left(parent);
    if (parent->parent && parent->parent->right) {
      parent->parent->right->color = cBLACK;
    } else if (root_ == parent) {
      root_->right->color = cBLACK;
    }
  } else {
    rotate_right(parent);
    if (parent->parent && parent->parent->left) {
      parent->parent->left->color = cBLACK;
    } else if (root_ == parent) {
      root_->left->color = cBLACK;
    }
  }
}

// Printing ===================================================================
template <typename K, typename M>
std::string rbtree<K, M>::print_Nodes(const Node *node, int offset,
                                      bool last_node) const {
  std::string str{};

  if (node) {
    str = std::string(offset, ' ');
    if (last_node) {
      str += "R---";
    } else {
      str += "L---";
    }
    if (node->color == cRED) {
      str += "{R:";
    } else {
      str += "{B:";
    }

    int buff = 50;
    char *char_str = new char[buff]{};
    std::snprintf(char_str, buff, "%d", node->pair->first);
    str += std::string(char_str);
    str += "}\n";

    if (char_str) {
      delete[] char_str;
    }

    str += print_Nodes(node->left, offset + 4, false);
    str += print_Nodes(node->right, offset + 4, true);
  }

  return str;
}

// TreeIterator methods ====================================================

// rbtree iterator class constructors ----------------------------------
template <typename K, typename M>
rbtree<K, M>::iterator::TreeIterator(Node *node, Node *root, Node *fict_elem)
    : ptr_{node}, first_{root}, last_{fict_elem} {}

template <typename K, typename M>
rbtree<K, M>::iterator::TreeIterator(const iterator &other)
    : ptr_{other.ptr_}, first_{other.first_}, last_{other.last_} {}

// rbtree iterator operators ------------------------------------------
template <typename K, typename M>
auto rbtree<K, M>::iterator::operator=(const iterator &other) -> iterator & {
  ptr_ = other.ptr_;
  first_ = other.first_;
  last_ = other.last_;

  return *this;
}

template <typename K, typename M>
auto rbtree<K, M>::iterator::operator--() -> iterator & {
  Node *max_node = find_max(first_);

  if (last_ == max_node) {
    std::swap(ptr_, last_);
  } else if (ptr_) {
    if (ptr_->left) {
      ptr_ = find_max(ptr_->left);
    } else {
      if (ptr_ != find_min(first_)) {
        Node *parent = ptr_->parent;

        while (parent && ptr_ == parent->left) {
          ptr_ = parent;
          parent = parent->parent;
        }

        ptr_ = parent;
      }
    }
  }

  return *this;
}

template <typename K, typename M>
auto rbtree<K, M>::iterator::operator++() -> iterator & {
  Node *max_node = find_max(first_);

  if (ptr_ == max_node) {
    std::swap(ptr_, last_);
  } else if (ptr_ && last_ != max_node) {
    if (ptr_->right) {
      ptr_ = find_min(ptr_->right);
    } else {
      Node *parent = ptr_->parent;

      while (parent && ptr_ == parent->right) {
        ptr_ = parent;
        parent = parent->parent;
      }

      ptr_ = parent;
    }
  }

  return *this;
}

template <typename K, typename M>
auto rbtree<K, M>::iterator::operator++(int) -> iterator {
  iterator copy{*this};

  ++*this;

  return copy;
}

template <typename K, typename M>
auto rbtree<K, M>::iterator::operator--(int) -> iterator {
  iterator copy{*this};

  --*this;

  return copy;
}

template <typename K, typename M>
auto rbtree<K, M>::iterator::operator+(size_type shift) const -> iterator {
  iterator copy{*this};

  for (size_type i = 0; i < shift; i++) {
    ++copy;
  }

  return copy;
}

template <typename K, typename M>
auto rbtree<K, M>::iterator::operator-(size_type shift) const -> iterator {
  iterator copy{*this};

  for (size_type i = 0; i < shift; i++) {
    --copy;
  }

  return copy;
}

template <typename K, typename M>
void rbtree<K, M>::iterator::operator+=(size_type shift) {
  for (size_type i = 0; i < shift; i++) {
    ++*this;
  }
}

template <typename K, typename M>
void rbtree<K, M>::iterator::operator-=(size_type shift) {
  for (size_type i = 0; i < shift; i++) {
    --*this;
  }
}

template <typename K, typename M>
bool rbtree<K, M>::iterator::operator==(iterator other) const {
  return (ptr_ == other.ptr_ && first_ == other.first_ && last_ == other.last_)
             ? true
             : false;
}

template <typename K, typename M>
bool rbtree<K, M>::iterator::operator!=(iterator other) const {
  return (ptr_ != other.ptr_ || first_ != other.first_ || last_ != other.last_)
             ? true
             : false;
}

template <typename K, typename M>
std::pair<const K, M &> rbtree<K, M>::iterator::operator*() {
  return std::pair<const K, M &>{ptr_->pair->first, ptr_->pair->second};
}

// TreeConstIterator methods ===============================================

// TreeConstIterator constructors ------------------------------------------
template <typename K, typename M>
rbtree<K, M>::const_iterator::TreeConstIterator(Node *node, Node *root,
                                                Node *fict_elem)
    : ptr_{node}, first_{root}, last_{fict_elem} {}

template <typename K, typename M>
rbtree<K, M>::const_iterator::TreeConstIterator(const const_iterator &other)
    : ptr_{other.ptr_}, first_{other.first_}, last_{other.last_} {}

// TreeConstIterator converter -  -  -  -  -  -  -  -  -  -  -  -  -  -  -
template <typename K, typename M>
auto rbtree<K, M>::const_iterator::convert_to_iterator() const -> iterator {
  return iterator{ptr_, first_, last_};
}

// TreeConstIterator operators --------------------------------------------
template <typename K, typename M>
auto rbtree<K, M>::const_iterator::operator=(const const_iterator &other)
    -> const_iterator & {
  ptr_ = other.ptr_;
  first_ = other.first_;
  last_ = other.last_;

  return *this;
}

template <typename K, typename M>
auto rbtree<K, M>::const_iterator::operator--() -> const_iterator & {
  Node *max_node = find_max(first_);

  if (last_ == max_node) {
    std::swap(ptr_, last_);
  } else if (ptr_) {
    if (ptr_->left) {
      ptr_ = find_max(ptr_->left);
    } else {
      if (ptr_ != find_min(first_)) {
        Node *parent = ptr_->parent;

        while (parent && ptr_ == parent->left) {
          ptr_ = parent;
          parent = parent->parent;
        }

        ptr_ = parent;
      }
    }
  }

  return *this;
}

template <typename K, typename M>
auto rbtree<K, M>::const_iterator::operator++() -> const_iterator & {
  Node *max_node = find_max(first_);

  if (ptr_ == max_node) {
    std::swap(ptr_, last_);
  } else if (ptr_ && last_ != max_node) {
    if (ptr_->right) {
      ptr_ = find_min(ptr_->right);
    } else {
      Node *parent = ptr_->parent;

      while (parent && ptr_ == parent->right) {
        ptr_ = parent;
        parent = parent->parent;
      }

      ptr_ = parent;
    }
  }

  return *this;
}

template <typename K, typename M>
auto rbtree<K, M>::const_iterator::operator++(int) -> const_iterator {
  const_iterator copy{*this};

  ++*this;

  return copy;
}

template <typename K, typename M>
auto rbtree<K, M>::const_iterator::operator--(int) -> const_iterator {
  const_iterator copy{*this};

  --*this;

  return copy;
}

template <typename K, typename M>
auto rbtree<K, M>::const_iterator::operator+(size_type shift) const
    -> const_iterator {
  const_iterator copy{*this};

  for (size_type i = 0; i < shift; i++) {
    ++copy;
  }

  return copy;
}

template <typename K, typename M>
auto rbtree<K, M>::const_iterator::operator-(size_type shift) const
    -> const_iterator {
  const_iterator copy{*this};

  for (size_type i = 0; i < shift; i++) {
    --copy;
  }

  return copy;
}

template <typename K, typename M>
void rbtree<K, M>::const_iterator::operator+=(size_type shift) {
  for (size_type i = 0; i < shift; i++) {
    ++*this;
  }
}

template <typename K, typename M>
void rbtree<K, M>::const_iterator::operator-=(size_type shift) {
  for (size_type i = 0; i < shift; i++) {
    --*this;
  }
}

template <typename K, typename M>
bool rbtree<K, M>::const_iterator::operator==(const_iterator other) const {
  return (ptr_ == other.ptr_ && first_ == other.first_ && last_ == other.last_)
             ? true
             : false;
}

template <typename K, typename M>
bool rbtree<K, M>::const_iterator::operator!=(const_iterator other) const {
  return (ptr_ != other.ptr_ || first_ != other.first_ || last_ != other.last_)
             ? true
             : false;
}

template <typename K, typename M>
auto rbtree<K, M>::const_iterator::operator*() const -> const value_type {
  return *ptr_->pair;
}

}  // namespace s21

#endif  // SRC_CONTAINERS_TREE_H_
