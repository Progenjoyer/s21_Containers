#ifndef S21_ARRAY_H
#define S21_ARRAY_H

#include <cstddef>
#include <initializer_list>
#include <algorithm>
#include <iostream>

namespace s21 {

template <typename T, size_t N>
class array {
 public:
  // member types
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using iterator = T *;
  using const_iterator = const T *;
  using size_type = size_t;
  // constructors
  array();
  array(std::initializer_list<value_type> const &items);
  array(const array &a);
  array(array &&a);
  // destructor
  ~array();
  // operator overload
  array<T, N> &operator=(array &&a);
  // element accessors
  reference at(size_type pos);
  reference operator[](size_type pos);
  const_reference front();
  const_reference back();
  iterator data();
  // iterators
  iterator begin();
  iterator end();
  // capacity methods
  bool empty();
  size_type size();
  size_type max_size();
  // modifiers
  void swap(array &other);
  void fill(const_reference value);

 private:
  size_type size_ = N;
  value_type data_[N];
};
// constructor definitions
template <typename T, size_t N>
array<T, N>::array() : size_(N) {}

template <typename T, size_t N>
array<T, N>::array(std::initializer_list<value_type> const &items)
    : size_(items.size()) {
  size_type i = 0;
  for (const auto &item : items) {
    data_[i] = item;
    i++;
  }
}

template <typename T, size_t N>
array<T, N>::array(const array &a) : size_(a.size_) {
  for (size_type i = 0; i < size_; ++i) {
    data_[i] = a.data_[i];
  }
}

template <typename T, size_t N>
array<T, N>::array(array &&a) : size_(a.size_) {
  std::move(a.data_, a.data_ + N, data_);
  a.size_ = 0;
}
// destructor definition
template <typename T, size_t N>
array<T, N>::~array() {}
// operator overload definition
template <typename T, size_t N>
array<T, N> &array<T, N>::operator=(array &&a) {
  if (this != &a) {
    std::swap(data_, a.data_);
    std::swap(size_, a.size_);
  }
  return *this;
}
// element accessor definitions
template <typename T, size_t N>
typename array<T, N>::reference array<T, N>::at(size_type pos) {
  if (pos >= size_) {
    throw std::out_of_range("Index out of range");
  }
  return data_[pos];
}

template <typename T, size_t N>
typename array<T, N>::reference array<T, N>::operator[](size_type pos) {
  return *(data_ + pos);
}

template <typename T, size_t N>
typename array<T, N>::const_reference array<T, N>::front() {
  return data_[0];
}

template <typename T, size_t N>
typename array<T, N>::const_reference array<T, N>::back() {
  return data_[size_ - 1];
}

template <typename T, size_t N>
typename array<T, N>::iterator array<T, N>::data() {
  return data_;
}
// iterator definitions
template <typename T, size_t N>
typename array<T, N>::iterator array<T, N>::begin() {
  return data_;
}

template <typename T, size_t N>
typename array<T, N>::iterator array<T, N>::end() {
  return data_ + size_;
}
// definitions of capacity methods
template <typename T, size_t N>
bool array<T, N>::empty() {
  return size_ == 0;
}

template <typename T, size_t N>
typename array<T, N>::size_type array<T, N>::size() {
  return size_;
}

template <typename T, size_t N>
typename array<T, N>::size_type array<T, N>::max_size() {
  return N;
}
// definitions of modification methods
template <typename T, size_t N>
void array<T, N>::swap(array &other) {
  value_type temp;
  for (size_type i = 0; i < size_; ++i) {
    temp = other.data_[i];
    other.data_[i] = data_[i];
    data_[i] = temp;
  }
}

template <typename T, size_t N>
void array<T, N>::fill(const_reference value) {
  for (size_type i = 0; i < N; ++i) {
    data_[i] = value;
  }
}
};  // namespace s21

#endif