#ifndef SRC_SET_S21_SET_H
#define SRC_SET_S21_SET_H

#include <cstddef>
#include <initializer_list>
#include <utility>

namespace s21 {

template <typename Key>
class set {
 private:
  struct Tree {
    Key data;
    Tree* left;
    Tree* right;
    Tree* parent;
    explicit Tree(const Key& value)
        : data(value), left(nullptr), right(nullptr), parent(nullptr) {}
  };
  Tree* root_;
  size_t size_;

  Tree* copy_tree(Tree* tree, Tree* parent);
  void delete_tree(Tree* tree);

 public:
  using key_type = Key;
  using value_type = Key;
  using size_type = size_t;
  using reference = value_type&;
  using const_reference = const value_type&;

  class iterator;
  class const_iterator;
  set();
  set(std::initializer_list<value_type> const& items);
  set(const set& s);
  set(set&& s) noexcept;
  ~set();
  set& operator=(const set& other);
  set& operator=(set&& s) noexcept;

  bool empty() const;
  size_type size() const;
  size_type max_size() const;
  void clear();
  std::pair<iterator, bool> insert(const value_type& value);
  void erase(iterator pos);
  void swap(set& other);
  void merge(set& other);
  int count(const key_type& key) const;

  iterator find(const key_type& key);
  bool contains(const key_type& key) const;

  iterator begin();
  iterator end();
  const_iterator cbegin() const;
  const_iterator cend() const;

  class iterator {
   public:
    iterator() : tree_(nullptr), root_(nullptr) {}
    iterator(Tree* tree, Tree* root) : tree_(tree), root_(root) {}

    value_type& operator*() const { return tree_->data; }
    Tree* get_tree() const { return tree_; }  // Геттер для получения дерева

    iterator& operator++() {
      if (!tree_) return *this;
      if (tree_->right) {
        tree_ = tree_->right;
        while (tree_->left) tree_ = tree_->left;
      } else {
        Tree* parent = tree_->parent;
        while (parent && tree_ == parent->right) {
          tree_ = parent;
          parent = parent->parent;
        }
        tree_ = parent;
      }
      return *this;
    }

    iterator operator++(int) {
      iterator temp = *this;
      ++(*this);
      return temp;
    }

    iterator& operator--() {
      if (!tree_) {
        tree_ = root_;
        if (!tree_) return *this;
        while (tree_->right) tree_ = tree_->right;
      } else if (tree_->left) {
        tree_ = tree_->left;
        while (tree_->right) tree_ = tree_->right;
      } else {
        Tree* parent = tree_->parent;
        while (parent && tree_ == parent->left) {
          tree_ = parent;
          parent = parent->parent;
        }
        tree_ = parent;
      }
      return *this;
    }

    iterator operator--(int) {
      iterator temp = *this;
      --(*this);
      return temp;
    }

    bool operator==(const iterator& other) const {
      return tree_ == other.tree_;
    }

    bool operator!=(const iterator& other) const {
      return tree_ != other.tree_;
    }

   private:
    Tree* tree_;
    Tree* root_;
  };

  class const_iterator : public iterator {
   public:
    const_iterator() : iterator() {}
    const_iterator(Tree* tree, Tree* root) : iterator(tree, root) {}
    const_iterator(const iterator& it) : iterator(it) {}

    const_reference operator*() const {
      return this->get_tree()->data;
    }  // Используем get_tree()
  };
};

}  // namespace s21

#include "s21_set-inl.h"
#endif  // SRC_SET_S21_SET_H
