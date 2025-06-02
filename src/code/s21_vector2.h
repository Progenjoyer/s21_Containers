#ifndef SRC_CONTAINERS_VECTOR_H_
#define SRC_CONTAINERS_VECTOR_H_

#include <algorithm>
#include <initializer_list>
#include <limits>

namespace s21 {

template <typename T>
class vector2 {
 public:
  // Iterators internal classes
  class VectorIterator;
  class VectorConstIterator;
  
  // Aliases
  using value_type = T;
  using value_type_ptr = value_type *;
  using reference = value_type &;
  using const_reference = const value_type &;
  using iterator = VectorIterator;
  using const_iterator = VectorConstIterator;
  using size_type = std::size_t;

 private:
  size_type size_{};
  size_type capacity_{};
  value_type *arr_{};

 public:
  // Constructors and destructor
  vector2() = default;
  vector2(size_type n, const_reference value = value_type{});
  vector2(const std::initializer_list<value_type> &items);
  vector2(const vector2 &v);
  vector2(vector2 &&v) noexcept;
  ~vector2();

  // Assignment operators
  vector2 &operator=(vector2 &&v);
  vector2 &operator=(const vector2 &v);

  // Iterators methods
  iterator begin();
  iterator end();
  const_iterator cbegin() const;
  const_iterator cend() const;

  // Capacity methods
  bool empty() const;
  size_type size() const;
  size_type max_size() const;
  void reserve(size_type size);
  size_type capacity() const;
  void shrink_to_fit();

  // Accessors
  reference at(size_type pos) const;
  reference operator[](size_type pos) const;
  const_reference front() const;
  const_reference back() const;
  value_type_ptr data() const;

  // Modifiers methods
  void clear();
  iterator insert(const_iterator pos, const_reference value, size_type count = 1);
  iterator erase(const_iterator pos, const_iterator last_pos = const_iterator{});
  void push_back(const_reference value);
  void pop_back();
  void swap(vector2 &other);

  // insert_many - additional functions
  template <typename... Args>
  iterator insert_many(const_iterator pos, Args &&...args);

  template <typename... Args>
  reference insert_many_back(Args &&...args);

 private:
  // memory functions
  value_type_ptr arr_malloc(size_type size, size_type capacity);
  void free_arr();
};

// Vector iterators internal classes ================================

// Iterator class - internal vector class
template <typename T>
class vector2<T>::VectorIterator {
 private:
  value_type_ptr ptr_{};

 public:
  // Constructors
  VectorIterator() = default;
  VectorIterator(const value_type_ptr ptr);
  VectorIterator(const iterator &other);

  // Operators
  value_type_ptr base() const;
  iterator &operator=(const iterator &other);
  iterator &operator=(const value_type_ptr ptr);
  iterator &operator--();
  iterator &operator++();
  iterator operator--(int);
  iterator operator++(int);
  iterator operator+(const int shift);
  iterator operator-(const int shift);
  size_type operator-(const iterator &other);
  void operator-=(const int shift);
  void operator+=(const int shift);
  bool operator==(iterator other);
  bool operator!=(iterator other);
  reference operator*();

  // convert iterator to a const_iterator
  operator const_iterator() const noexcept { return const_iterator{ptr_}; }
};

// Const iterator class - internal vector class
template <typename T>
class vector2<T>::VectorConstIterator {
 private:
  value_type_ptr ptr_{};

 public:
  // Constructors
  VectorConstIterator() = default;
  VectorConstIterator(const value_type_ptr ptr);
  VectorConstIterator(const const_iterator &other);

  // Operators
  value_type_ptr base();
  const_iterator &operator=(const const_iterator &other);
  const_iterator &operator=(const value_type_ptr ptr);
  const_iterator &operator--();
  const_iterator &operator++();
  const_iterator operator--(int);
  const_iterator operator++(int);
  const_iterator operator+(const int shift);
  const_iterator operator-(const int shift);
  size_type operator-(const const_iterator &other);
  void operator-=(const int shift);
  void operator+=(const int shift);
  bool operator==(const_iterator other);
  bool operator!=(const_iterator other);
  const_reference operator*();
};

// Vector methods definitions ===========================================

// memory management private methods -----------------------------------
template <typename T>
typename vector2<T>::value_type_ptr vector2<T>::arr_malloc(size_type size, size_type capacity) {
  size_ = size;
  capacity_ = capacity;

  return new value_type[capacity_]{};
}

template <typename T>
void vector2<T>::free_arr() {
  if (arr_ != nullptr) {
    delete[] arr_;
    arr_ = nullptr;
  }
  size_ = capacity_ = 0;
}

// Constructors -------------------------------------------------------
template <typename T>
vector2<T>::vector2(size_type n, const_reference value) : arr_{arr_malloc(n, n)} {
  if (size_) {
    std::uninitialized_fill(arr_, arr_ + size_, value);
  }
}

template <typename T>
vector2<T>::vector2(const std::initializer_list<value_type> &items)
    : arr_{arr_malloc(items.size(), items.size())} {
  std::uninitialized_copy(items.begin(), items.begin() + size_, arr_);
}

template <typename T>
vector2<T>::vector2(const vector2 &v)
    : arr_{arr_malloc(v.size_, v.capacity_)} {
  std::uninitialized_copy(v.arr_, v.arr_ + v.size_, arr_);
}

template <typename T>
vector2<T>::vector2(vector2 &&v) noexcept
    : size_{std::exchange(v.size_, 0)},
      capacity_{std::exchange(v.capacity_, 0)},
      arr_{std::exchange(v.arr_, nullptr)} {}

// Destructor
template <typename T>
vector2<T>::~vector2() {
  free_arr();
}

// assignment operators -------------------------------
template <typename T>
auto vector2<T>::operator=(vector2 &&v) -> vector2 & {
  if (this != &v) {
    free_arr();
    new (this) vector2{std::move(v)};
  }

  return *this;
}

template <typename T>
auto vector2<T>::operator=(const vector2 &v) -> vector2 & {
  if (this != &v) {
    free_arr();
    new (this) vector2{v};
  }

  return *this;
}

// vector2 iterator function ------------------------------
template <typename T>
auto vector2<T>::begin() -> iterator {
  return iterator{arr_};
}

template <typename T>
auto vector2<T>::end() -> iterator {
  return iterator{arr_ + size_};
}

template <typename T>
auto vector2<T>::cbegin() const -> const_iterator {
  return const_iterator{arr_};
}

template <typename T>
auto vector2<T>::cend() const -> const_iterator {
  return const_iterator{arr_ + size_};
}

// capacity functions ------------------------------
template <typename T>
bool vector2<T>::empty() const {
  return (size_) ? false : true;
}

template <typename T>
auto vector2<T>::size() const -> size_type {
  return size_;
}

template <typename T>
auto vector2<T>::max_size() const -> size_type {
  return std::numeric_limits<size_type>::max() / sizeof(value_type) / 2;
}

// allocate storage of size elements and copies current array elements 
// to a newely allocated array
template <typename T>
void vector2<T>::reserve(size_type size) {
  if (size > max_size()) {
    throw std::length_error("vector2::reserve() - size > max_size()");
  }

  if (size > capacity_) {
    capacity_ = size;
    value_type_ptr new_arr = new value_type[size]{};
    std::uninitialized_copy(arr_, arr_ + size_, new_arr);
    delete[] arr_;
    if (capacity_) {
        arr_ = new_arr;
    } else {
        arr_ = nullptr;
    }
  }
}

template <typename T>
auto vector2<T>::capacity() const -> size_type {
  return capacity_;
}

// reduces memory usage by freeing unused memory
template <typename T>
void vector2<T>::shrink_to_fit() {
  if (size_ != capacity_) {
    capacity_ = size_;
    value_type_ptr new_arr = new value_type[size_]{};
    std::copy(arr_, arr_ + size_, new_arr);
    delete[] arr_;
    arr_ = (capacity_) ? new_arr : nullptr;
  }
}

// Accessors ----------------------------------------------
template <typename T>
auto vector2<T>::at(size_type pos) const -> value_type & {
  if (pos >= size_) {
    throw std::out_of_range("vector2::at() - pos out of vector range");
  }

  return *(arr_ + pos);
}

template <typename T>
auto vector2<T>::operator[](size_type pos) const -> value_type & {
  return *(arr_ + pos);
}

template <typename T>
auto vector2<T>::front() const -> const_reference {
  return *arr_;
}

template <typename T>
auto vector2<T>::back() const -> const_reference {
  return *(arr_ + size_ - 1);
}

template <typename T>
auto vector2<T>::data() const -> value_type_ptr {
  return arr_;
}

// Modifiers methods -------------------------------------
template <typename T>
void vector2<T>::clear() {
  size_ = 0;
}

template <typename T>
auto vector2<T>::insert(const_iterator pos, const_reference value,
                       size_type count) -> iterator {
  if (pos.base() < arr_ || pos.base() > arr_ + size_) {
    throw std::out_of_range("vector2::insert() - out of range vector");
  }

  size_type insert_pos = pos - cbegin();
  size_type new_size = size_ + count;

  if (capacity_ < new_size) {
    reserve((capacity_ * 2 >= new_size) ? capacity_ * 2 : new_size);
  }

  std::move_backward(arr_ + insert_pos, arr_ + size_, arr_ + size_ + count);
  std::uninitialized_fill(arr_ + insert_pos, arr_ + insert_pos + count, value);

  size_ = new_size;

  return begin() + insert_pos;
}

template <typename T>
auto vector2<T>::erase(const_iterator pos, const_iterator last_pos) -> iterator {
  if (last_pos.base() == nullptr) {
    last_pos = pos + 1;
  }

  if (pos.base() < arr_ || pos.base() > arr_ + capacity_ ||
      last_pos.base() < arr_ || last_pos.base() > arr_ + capacity_ ||
      last_pos.base() < pos.base()) {
    throw std::range_error("vector2::erase() - invalid vector range");
  }

  size_type range = last_pos - pos;

  if (range) {
    std::copy(pos.base() + range, arr_ + size_, pos.base());
    size_ -= range;
  }

  return iterator{pos.base()};
}

template <typename T>
void vector2<T>::push_back(const_reference value) {
  if (size_ == capacity_) {
    reserve((capacity_) ? capacity_ * 2 : 1);
  }

  arr_[size_++] = value;
}

template <typename T>
void vector2<T>::pop_back() {
  if (size_) {
    size_--;
  }
}

template <typename T>
void vector2<T>::swap(vector2 &other) {
  std::swap(other.size_, size_);
  std::swap(other.capacity_, capacity_);
  std::swap(other.arr_, arr_);
}

// insert_many and insert_many_back - additional functions
template <typename T>
template <typename... Args>
auto vector2<T>::insert_many(const_iterator pos, Args &&...args) -> iterator {
  size_type insert_pos = pos - cbegin();

  if (size_ == capacity_) {
    reserve((capacity_) ? capacity_ * 2 : 1);
  }

  std::move_backward(arr_ + insert_pos, arr_ + size_, arr_ + size_ + 1);

  new (arr_ + insert_pos) value_type(std::forward<Args>(args)...);
  ++size_;

  return iterator{arr_ + insert_pos};
}

template <typename T>
template <typename... Args>
auto vector2<T>::insert_many_back(Args &&...args) -> reference {
  if (size_ == capacity_) {
    reserve((capacity_) ? capacity_ * 2 : 1);
  }

  new (arr_ + size_) value_type{std::forward<Args>(args)...};
  ++size_;

  return *(arr_ + size_ - 1);
}

// Vector iterator classes defenitions ========================================

// VectorIterator class constructors ------------------------------------------
template <typename T>
vector2<T>::iterator::VectorIterator(const value_type_ptr ptr) : ptr_{ptr} {}

template <typename T>
vector2<T>::iterator::VectorIterator(const iterator &other) : ptr_{other.ptr_} {}

// VectorIterator class operatoors --------------------------------------------
template <typename T>
auto vector2<T>::iterator::base() const -> value_type_ptr {
  return ptr_;
}

template <typename T>
auto vector2<T>::iterator::operator=(const iterator &other) -> iterator & {
  ptr_ = other.ptr_;

  return *this;
}

template <typename T>
auto vector2<T>::iterator::operator=(const value_type_ptr ptr) -> iterator & {
  ptr_ = ptr;

  return *this;
}

template <typename T>
auto vector2<T>::iterator::operator--() -> iterator & {
  ptr_--;

  return *this;
}

template <typename T>
auto vector2<T>::iterator::operator--(int) -> iterator {
  iterator copy{*this};
  ptr_--;

  return copy;
}

template <typename T>
auto vector2<T>::iterator::operator++() -> iterator & {
  ++ptr_;

  return *this;
}

template <typename T>
auto vector2<T>::iterator::operator++(int) -> iterator {
  iterator copy{*this};
  ++ptr_;

  return copy;
}

template <typename T>
auto vector2<T>::iterator::operator-(const int shift) -> iterator {
  iterator copy{*this};
  copy.ptr_ -= shift;

  return copy;
}

template <typename T>
auto vector2<T>::iterator::operator-(const iterator &other) -> size_type {
  return (ptr_ > other.ptr_) ? ptr_ - other.ptr_ : other.ptr_ - ptr_;
}

template <typename T>
auto vector2<T>::iterator::operator+(const int shift) -> iterator {
  iterator copy{*this};
  copy.ptr_ += shift;

  return copy;
}

template <typename T>
void vector2<T>::iterator::operator-=(const int shift) {
  ptr_ -= shift;
}

template <typename T>
void vector2<T>::iterator::operator+=(const int shift) {
  ptr_ += shift;
}

template <typename T>
bool vector2<T>::iterator::operator==(iterator other) {
  return ptr_ == other.ptr_;
}

template <typename T>
bool vector2<T>::iterator::operator!=(iterator other) {
  return ptr_ != other.ptr_;
}

template <typename T>
auto vector2<T>::iterator::operator*() -> reference {
  if (!ptr_) {
    throw std::invalid_argument(
        "iterator::operator* - try to dereference an empty iterator");
  }

  return *ptr_;
}

// Vector const iterator classes defenitions ===================================

// VectorConstIterator class constructors --------------------------------------
template <typename T>
vector2<T>::const_iterator::VectorConstIterator(const value_type_ptr ptr) : ptr_{ptr} {}

template <typename T>
vector2<T>::const_iterator::VectorConstIterator(const const_iterator &other)
    : ptr_{other.ptr_} {}

// VectorConstIterator class operators -----------------------------------------
template <typename T>
auto vector2<T>::const_iterator::base() -> value_type_ptr {
  return ptr_;
}

template <typename T>
auto vector2<T>::const_iterator::operator*() -> const_reference {
  if (!ptr_) {
    throw std::invalid_argument(
        "const_iterator::operator* - invalid argument, pointer is empty");
  }

  return *ptr_;
}

template <typename T>
auto vector2<T>::const_iterator::operator=(const const_iterator &other) -> const_iterator & {
  ptr_ = other.ptr_;

  return *this;
}

template <typename T>
auto vector2<T>::const_iterator::operator=(const value_type_ptr ptr) -> const_iterator & {
  ptr_ = ptr;

  return *this;
}

template <typename T>
auto vector2<T>::const_iterator::operator--() -> const_iterator & {
  ptr_--;

  return *this;
}

template <typename T>
auto vector2<T>::const_iterator::operator--(int) -> const_iterator {
  const_iterator copy{*this};
  ptr_--;

  return copy;
}

template <typename T>
auto vector2<T>::const_iterator::operator++() -> const_iterator & {
  ++ptr_;

  return *this;
}

template <typename T>
auto vector2<T>::const_iterator::operator++(int) -> const_iterator {
  const_iterator copy{*this};
  ++ptr_;

  return copy;
}

template <typename T>
auto vector2<T>::const_iterator::operator-(const int shift) -> const_iterator {
  const_iterator copy{*this};
  copy.ptr_ -= shift;

  return copy;
}

template <typename T>
auto vector2<T>::const_iterator::operator-(const const_iterator &other) -> size_type {
  return (ptr_ > other.ptr_) ? ptr_ - other.ptr_ : other.ptr_ - ptr_;
}

template <typename T>
auto vector2<T>::const_iterator::operator+(const int shift) -> const_iterator {
  const_iterator copy{*this};
  copy.ptr_ += shift;

  return copy;
}

template <typename T>
void vector2<T>::const_iterator::operator-=(const int shift) {
  ptr_ -= shift;
}

template <typename T>
void vector2<T>::const_iterator::operator+=(const int shift) {
  ptr_ += shift;
}

template <typename T>
bool vector2<T>::const_iterator::operator==(const_iterator other) {
  return ptr_ == other.ptr_;
}

template <typename T>
bool vector2<T>::const_iterator::operator!=(const_iterator other) {
  return ptr_ != other.ptr_;
}

}  // namespace s21

#endif  // SRC_CONTAINERS_VECTOR_H_
