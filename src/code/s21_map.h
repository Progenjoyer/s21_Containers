#ifndef SRC_CONTAINERS_MAP_H_
#define SRC_CONTAINERS_MAP_H_

#include <initializer_list>
#include <limits>
#include <string>

#include "./s21_rbtree.h"

namespace s21 {
template <typename K, typename M>
class map {
 public:
  // Aliases
  typedef typename rbtree<K, M>::const_iterator MapConstIterator;
  typedef typename rbtree<K, M>::iterator MapIterator;
  using key_type = K;
  using mapped_type = M;
  using value_type = std::pair<K, M>;
  using reference = value_type &;
  using const_reference = const value_type &;
  using iterator = MapIterator;
  using const_iterator = MapConstIterator;
  using size_type = std::size_t;
  using pair_iterator_bool = std::pair<iterator, bool>;

 private:
  rbtree<key_type, mapped_type> tree_{};

 public:
  // Constructors and destructor
  map() noexcept = default;
  map(std::initializer_list<value_type> const &items);
  map(const map &m);
  map(map &&m);
  ~map() {}

  // Assignment operators
  map &operator=(map &&m);
  map &operator=(const map &m);

  // Accessors
  mapped_type &at(const key_type &key) const;
  mapped_type &operator[](const key_type &key);
  const mapped_type &operator[](const key_type &key) const;

  // Iterator methods
  iterator begin();
  iterator end();
  const_iterator cbegin() const;
  const_iterator cend() const;

  // Capacity methods
  bool empty() const;
  size_type size() const;
  size_type max_size() const;

  // Map Modifiers methods
  void clear();
  pair_iterator_bool insert(const_reference value);
  pair_iterator_bool insert(const key_type &key, const mapped_type &obj);
  pair_iterator_bool insert_or_assign(const key_type &key,
                                      const mapped_type &obj);
  void erase(const_iterator pos);
  void swap(map &other);
  void merge(map &other);

  // insert_many - additional function
  template <typename... Args>
  std::pair<iterator, bool> insert_many(Args &&...args);

  // Map Lookup
  bool contains(const key_type &key) const;
};

// Constructors ----------------------------------------------------------------
template <typename K, typename M>
map<K, M>::map(std::initializer_list<value_type> const &items) : tree_{items} {}

template <typename K, typename M>
map<K, M>::map(const map &m) : tree_{m.tree_} {}

template <typename K, typename M>
map<K, M>::map(map &&m) : tree_{std::move(m.tree_)} {}

// Assignment operators -------------------------------------------------------
template <typename K, typename M>
auto map<K, M>::operator=(map &&m) -> map & {
  if (this != &m) {
    tree_.clear();
    new (this) map{std::move(m)};
  }

  return *this;
}

template <typename K, typename M>
auto map<K, M>::operator=(const map &m) -> map & {
  if (this != &m) {
    tree_.clear();
    new (this) map{m};
  }

  return *this;
}

// Accessors ------------------------------------------------------------------
template <typename K, typename M>
auto map<K, M>::at(const key_type &key) const -> mapped_type & {
  auto itr = tree_.find(key);

  if (itr == tree_.end()) {
    throw std::out_of_range("map::at() - element not found");
  }

  return (*itr).second;
}

template <typename K, typename M>
auto map<K, M>::operator[](const key_type &key) -> mapped_type & {
  auto itr = tree_.find(key);

  if (itr == tree_.end()) {
    itr = tree_.insert({key, mapped_type{}});
  }

  return (*itr).second;
}

template <typename K, typename M>
auto map<K, M>::operator[](const key_type &key) const -> const mapped_type & {
  return (*tree_.find(key)).second;
}

// Map iterator methods --------------------------------------------------------
template <typename K, typename M>
auto map<K, M>::begin() -> iterator {
  return tree_.begin();
}

template <typename K, typename M>
auto map<K, M>::end() -> iterator {
  return tree_.end();
}

template <typename K, typename M>
auto map<K, M>::cbegin() const -> const_iterator {
  return tree_.cbegin();
}

template <typename K, typename M>
auto map<K, M>::cend() const -> const_iterator {
  return tree_.cend();
}

// Capacity methods ------------------------------------------------------------
template <typename K, typename M>
bool map<K, M>::empty() const {
  bool result = false;
  if (!tree_.size()) result = true;

  return result;
}

template <typename K, typename M>
auto map<K, M>::size() const -> size_type {
  return tree_.size();
}

template <typename K, typename M>
auto map<K, M>::max_size() const -> size_type {
  return tree_.max_size();
}

// Map modifiers methods ------------------------------------------------------
template <typename K, typename M>
void map<K, M>::clear() {
  tree_.clear();
}

template <typename K, typename M>
auto map<K, M>::insert(const_reference value) -> pair_iterator_bool {
  auto itr = tree_.insert(value);

  return (itr != tree_.end())
             ? pair_iterator_bool{itr, true}
             : pair_iterator_bool{tree_.find(value.first), false};
}

template <typename K, typename M>
auto map<K, M>::insert(const key_type &key,
                       const mapped_type &obj) -> pair_iterator_bool {
  auto itr = tree_.insert({key, obj});

  return (itr != end()) ? pair_iterator_bool{itr, true}
                        : pair_iterator_bool{tree_.find(key), false};
}

template <typename K, typename M>
auto map<K, M>::insert_or_assign(const key_type &key,
                                 const mapped_type &obj) -> pair_iterator_bool {
  auto itr = tree_.find(key);
  bool obj_exists{false};

  if (itr == tree_.end()) {
    itr = tree_.insert({key, obj});
    obj_exists = true;
  } else {
    (*itr).second = obj;
  }

  return pair_iterator_bool{itr, obj_exists};
}

template <typename K, typename M>
void map<K, M>::erase(const_iterator pos) {
  tree_.erase((*pos).first);
}

template <typename K, typename M>
void map<K, M>::swap(map &other) {
  std::swap(tree_, other.tree_);
}

template <typename K, typename M>
void map<K, M>::merge(map &other) {
  tree_.merge(other.tree_);
}

// insert_many - additional method
template <typename K, typename M>
template <typename... Args>
auto map<K, M>::insert_many(Args &&...args) -> std::pair<iterator, bool> {
  return tree_.insert_many(std::forward<Args>(args)...);
}

// checks if there is an element with key equivalent to key in the container
template <typename K, typename M>
bool map<K, M>::contains(const key_type &key) const {
  return (tree_.find(key) != tree_.end()) ? true : false;
}

}  // namespace s21

#endif  // SRC_CONTAINERS_MAP_H_
