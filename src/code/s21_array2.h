#ifndef SRC_CONTAINERS_ARRAY_H_
#define SRC_CONTAINERS_ARRAY_H_

#include <algorithm>
#include <initializer_list>
#include <iostream>

// #include "./s21_vector2.h"

namespace s21 {

template <typename T, std::size_t N>
class array2 {
 public:
  // Aliases
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using iterator = T *;
  using const_iterator = const T *;
  using size_type = std::size_t;

 private:
  value_type arr[N]{};
  size_type size_{N};

 public:
  // Constructors and destructor
  array2();
  array2(std::initializer_list<value_type> const &items);
  array2(const array2 &a);
  array2(array2 &&a) noexcept;
  ~array2();

  // Assignment operators
  array2 &operator=(const array2 &a);
  array2 &operator=(array2 &&a) noexcept;

  // Accessors
  constexpr reference at(size_type pos);
  constexpr reference operator[](size_type pos);
  reference front();
  const_reference front() const;
  reference back();
  const_reference back() const;
  iterator data();
  const_iterator data() const;

  // Iterators methods
  iterator begin();
  const_iterator cbegin() const;
  iterator end();
  const_iterator cend() const;

  // Capacity methods
  constexpr bool empty();
  constexpr size_type size();
  constexpr size_type max_size();

  // Modifiers methods
  void swap(array2 &other);
  void fill(const_reference value);
};

// Array definition ===============================================

// Constructors and destructor ------------------------------------
template <typename T, std::size_t N>
array2<T, N>::array2() : size_(N) {}

template <typename T, std::size_t N>
array2<T, N>::array2(std::initializer_list<value_type> const &items)
    : size_(N) {
  std::copy(items.begin(), items.end(), arr);
}

template <typename T, std::size_t N>
array2<T, N>::array2(const array2 &a) : size_(N) {
  std::copy(a.arr, a.arr + N, arr);
}

template <typename T, std::size_t N>
array2<T, N>::array2(array2 &&a) noexcept : size_(N) {
  std::move(a.arr, a.arr + N, arr);
}

template <typename T, std::size_t N>
array2<T, N>::~array2() {}

// Assignment operators --------------------------------------------
template <typename T, std::size_t N>
auto array2<T, N>::operator=(const array2 &a) -> array2 & {
  std::copy(a.arr, a.arr + N, arr);

  return *this;
}

template <typename T, std::size_t N>
auto array2<T, N>::operator=(array2 &&a) noexcept -> array2 & {
  for (std::size_t i = 0; i < N; ++i) {
    arr[i] = std::move(a.arr[i]);
  }

  return *this;
}

// array2 Element accessors ------------------------------------------
template <typename T, std::size_t N>
constexpr auto array2<T, N>::at(size_type pos) -> reference {
  if (pos >= N) {
    throw std::out_of_range("Out of range of the array");
  }

  return arr[pos];
}

template <typename T, std::size_t N>
constexpr auto array2<T, N>::operator[](size_type pos) -> reference {
  return arr[pos];
}

template <typename T, std::size_t N>
auto array2<T, N>::front() -> reference {
  return *arr;
}

template <typename T, std::size_t N>
auto array2<T, N>::front() const -> const_reference {
  return *arr;
}

template <typename T, std::size_t N>
auto array2<T, N>::back() -> reference {
  return arr[N - 1];
}

template <typename T, std::size_t N>
auto array2<T, N>::back() const -> const_reference {
  return arr[N - 1];
}

template <typename T, std::size_t N>
auto array2<T, N>::data() -> iterator {
  return arr;
}

template <typename T, std::size_t N>
auto array2<T, N>::data() const -> const_iterator {
  return arr;
}

template <typename T, std::size_t N>
auto array2<T, N>::begin() -> iterator {
  return iterator{arr};
}

template <typename T, std::size_t N>
auto array2<T, N>::cbegin() const -> const_iterator {
  return const_iterator{arr};
}

template <typename T, std::size_t N>
auto array2<T, N>::end() -> iterator {
  return iterator{arr + N};
}

template <typename T, std::size_t N>
auto array2<T, N>::cend() const -> const_iterator {
  return const_iterator{arr + N};
}

template <typename T, std::size_t N>
constexpr bool array2<T, N>::empty() {
  return N == 0;
}

template <typename T, std::size_t N>
constexpr auto array2<T, N>::size() -> size_type {
  return N;
}

template <typename T, std::size_t N>
constexpr auto array2<T, N>::max_size() -> size_type {
  return size();
}

template <typename T, std::size_t N>
void array2<T, N>::swap(array2 &other) {
  for (size_type i = 0; i < N; ++i) {
    std::swap(arr[i], other.arr[i]);
  }
}

template <typename T, std::size_t N>
void array2<T, N>::fill(const_reference value) {
  std::fill(data(), data() + N, value);
}

}  // namespace s21

#endif  // SRC_CONTAINERS_ARRAY_H_
