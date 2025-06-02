#ifndef SRC_SET_S21_SET_INL_H
#define SRC_SET_S21_SET_INL_H

#include "s21_set.h"

namespace s21 {

template <typename Key>
set<Key>::set() : root_(nullptr), size_(0) {}

template <typename Key>
set<Key>::set(std::initializer_list<value_type> const& items)
    : root_(nullptr), size_(0) {
  for (auto i : items) {
    insert(i);
  }
}

template <typename Key>
set<Key>::set(const set& s) : root_(nullptr), size_(0) {
  root_ = copy_tree(s.root_, nullptr);
  size_ = s.size_;
}

template <typename Key>
set<Key>::set(set&& s) : root_(s.root_), size_(s.size_) {
  s.root_ = nullptr;
  s.size_ = 0;
}

template <typename Key>
set<Key>& set<Key>::operator=(const set& other) {
  if (this != &other) {
    clear();
    root_ = copy_tree(other.root_, nullptr);
    size_ = other.size_;
  }
  return *this;
}

template <typename Key>
set<Key>& set<Key>::operator=(set&& s) {
  if (this != &s) {
    clear();
    root_ = s.root_;
    size_ = s.size_;
    s.root_ = nullptr;
    s.size_ = 0;
  }
  return *this;
}

template <typename Key>
set<Key>::~set() {
  delete_tree(root_);
}

template <typename Key>
typename set<Key>::Tree* set<Key>::copy_tree(Tree* tree, Tree* parent) {
  if (!tree) return nullptr;
  Tree* new_tree = new Tree(tree->data);
  new_tree->parent = parent;
  new_tree->left = copy_tree(tree->left, new_tree);
  new_tree->right = copy_tree(tree->right, new_tree);
  return new_tree;
}

template <typename Key>
void set<Key>::delete_tree(Tree* tree) {
  if (tree) {
    delete_tree(tree->left);
    delete_tree(tree->right);
    delete tree;
  }
}

template <typename Key>
void set<Key>::clear() {
  delete_tree(root_);
  root_ = nullptr;
  size_ = 0;
}

template <typename Key>
int set<Key>::count(const key_type& key) const {
  Tree* current = root_;
  while (current) {
    if (key == current->data)
      return 1;
    else if (key < current->data)
      current = current->left;
    else
      current = current->right;
  }
  return 0;
}

template <typename Key>
typename set<Key>::Tree* set<Key>::insert_node(const Key& value,
                                               bool allow_duplicates) {
  Tree* parent = nullptr;
  Tree* current = root_;

  while (current) {
    parent = current;
    if (!allow_duplicates && value == current->data) {
      return nullptr;
    }
    if (value < current->data) {
      current = current->left;
    } else {
      current = current->right;
    }
  }

  Tree* new_node = new Tree(value);
  new_node->parent = parent;

  if (!parent) {
    root_ = new_node;
  } else if (value < parent->data) {
    parent->left = new_node;
  } else {
    parent->right = new_node;
  }

  ++size_;
  return new_node;
}

template <typename Key>
std::pair<typename set<Key>::iterator, bool> set<Key>::insert(
    const value_type& value) {
  Tree* inserted = insert_node(value, false);
  if (!inserted) {
    return {find(value), false};
  }
  return {iterator(inserted, root_), true};
}

template <typename Key>
void set<Key>::erase(iterator pos) {
  Tree* target_node = pos.get_tree();
  if (!target_node) return;
  if (!target_node->left) {
    Tree* right_child = target_node->right;
    if (target_node->parent) {
      if (target_node == target_node->parent->left)
        target_node->parent->left = right_child;
      else
        target_node->parent->right = right_child;
    } else {
      root_ = right_child;
    }
    if (right_child) right_child->parent = target_node->parent;
  } else if (!target_node->right) {
    Tree* left_child = target_node->left;
    if (target_node->parent) {
      if (target_node == target_node->parent->left)
        target_node->parent->left = left_child;
      else
        target_node->parent->right = left_child;
    } else {
      root_ = left_child;
    }
    if (left_child) left_child->parent = target_node->parent;
  } else {
    Tree* successor = target_node->right;
    while (successor->left) successor = successor->left;
    Key successor_value = successor->data;
    erase(iterator(successor, root_));
    target_node->data = successor_value;
    return;
  }

  delete target_node;
  --size_;
}

template <typename Key>
void set<Key>::swap(set& other) {
  std::swap(root_, other.root_);
  std::swap(size_, other.size_);
}

template <typename Key>
void set<Key>::merge(set& other) {
  for (auto it = other.begin(); it != other.end();) {
    auto current = it++;
    std::pair<iterator, bool> result = insert(*current);
    if (result.second) {
      other.erase(current);
    }
  }
}

template <typename Key>
typename set<Key>::iterator set<Key>::find(const key_type& key) {
  Tree* current = root_;
  while (current) {
    if (key == current->data)
      return iterator(current, root_);
    else if (key < current->data)
      current = current->left;
    else
      current = current->right;
  }
  return end();
}

template <typename Key>
bool set<Key>::contains(const key_type& key) const {
  return count(key) > 0;
}

template <typename Key>
typename set<Key>::iterator set<Key>::begin() {
  Tree* current = root_;
  while (current && current->left) current = current->left;
  return iterator(current, root_);
}

template <typename Key>
typename set<Key>::iterator set<Key>::end() {
  return iterator(nullptr, root_);
}

template <typename Key>
typename set<Key>::const_iterator set<Key>::cbegin() const {
  Tree* current = root_;
  while (current && current->left) current = current->left;
  return const_iterator(current, root_);
}

template <typename Key>
typename set<Key>::const_iterator set<Key>::cend() const {
  return const_iterator(nullptr, root_);
}

template <typename Key>
bool set<Key>::empty() const {
  return size_ == 0;
}

template <typename Key>
typename set<Key>::size_type set<Key>::size() const {
  return size_;
}

template <typename Key>
typename set<Key>::size_type set<Key>::max_size() const {
  return std::numeric_limits<size_type>::max();
}

}  // namespace s21

#endif  // SRC_SET_S21_SET_INL_H
