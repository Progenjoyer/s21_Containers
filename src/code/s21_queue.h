#ifndef S21_QUEUE_H
#define S21_QUEUE_H

#include <cstddef>

#include "s21_list.h"

namespace s21 {

template <typename T>
class queue {
 public:
  // member types
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using size_type = std::size_t;
  // constructors
  queue();
  queue(std::initializer_list<value_type> const &items);
  queue(const queue &q);
  queue(queue &&q) noexcept;
  // destructor
  ~queue();
  // operator overload
  queue &operator=(queue &&q) noexcept;
  // element accessors
  const_reference front();
  const_reference back();
  // capacity methods
  bool empty();
  size_type size();
  // modifiers
  void push(const_reference value);
  void pop();
  void swap(queue &other);
  // bonus
  template <typename... Args>
  void insert_many_back(Args &&...args);

 private:
  list<T> data_;
};
// constructor definitions
template <typename T>
queue<T>::queue() : data_() {}

template <typename T>
queue<T>::queue(std::initializer_list<value_type> const &items)
    : data_(items) {}

template <typename T>
queue<T>::queue(const queue &q) : data_(q.data_) {}

template <typename T>
queue<T>::queue(queue &&q) noexcept : data_(std::move(q.data_)) {}
// destructor definition
template <typename T>
queue<T>::~queue() {}
// operator overload definition
template <typename T>
queue<T> &queue<T>::operator=(queue &&q) noexcept {
  if (this != &q) {
    data_ = std::move(q.data_);
  }
  return *this;
}
// element accessor definitions
template <typename T>
typename queue<T>::const_reference queue<T>::front() {
  return data_.front();
}

template <typename T>
typename queue<T>::const_reference queue<T>::back() {
  return data_.back();
}
// definitions of capacity methods
template <typename T>
bool queue<T>::empty() {
  return data_.empty();
}

template <typename T>
typename queue<T>::size_type queue<T>::size() {
  return data_.size();
}
// definitions of modification methods
template <typename T>
void queue<T>::push(const_reference value) {
  data_.push_back(value);
}

template <typename T>
void queue<T>::pop() {
  data_.pop_front();
}

template <typename T>
void queue<T>::swap(queue &other) {
  data_.swap(other.data_);
}
// bonus
template <typename T>
template <typename... Args>
void queue<T>::insert_many_back(Args &&...args) {
  (data_.push_back(std::forward<Args>(args)), ...);
}
}  // namespace s21

#endif
