#ifndef S21_LIST_INL_H
#define S21_LIST_INL_H
#include "s21_list.h"

namespace s21 {

template <typename T>
list<T>::list() : front_(nullptr), back_(nullptr), size_(0) {}

template <typename T>
list<T>::list(const list<value_type>& other)
    : front_(nullptr), back_(nullptr), size_(0) {
  copy_list(other);
}

template <typename T>
list<T>::list(list<value_type>&& other)
    : front_(nullptr), back_(nullptr), size_(0) {
  move_list(std::move(other));
}

template <typename T>
list<T>::list(std::initializer_list<value_type> init_list)
    : front_(nullptr), back_(nullptr), size_(0) {
  for (const auto& val : init_list) {
    push_back(val);
  }
}

template <typename T>
list<T>::list(size_type n) : front_(nullptr), back_(nullptr), size_(0) {
  for (size_type i = 0; i < n; ++i) {
    push_back(T());
  }
}

template <typename T>
list<T>::~list() {
  free_memory();
}

template <typename T>
void list<T>::copy_list(const list<T>& other) {
  for (Node* current = other.front_; current; current = current->next) {
    push_back(current->data);
  }
}

template <typename T>
void list<T>::move_list(list<T>&& other) {
  front_ = other.front_;
  back_ = other.back_;
  size_ = other.size_;
  other.front_ = other.back_ = nullptr;
  other.size_ = 0;
}

template <typename T>
void list<T>::free_memory() {
  while (!empty()) {
    pop_front();
  }
}

template <typename T>
list<T>& list<T>::operator=(const list<T>& other) {
  if (this != &other) {
    free_memory();
    copy_list(other);
  }
  return *this;
}

template <typename T>
list<T>& list<T>::operator=(list<T>&& other) {
  if (this != &other) {
    free_memory();
    move_list(std::move(other));
  }
  return *this;
}

template <typename T>
bool list<T>::empty() const {
  return size_ == 0;
}

template <typename T>
typename list<T>::size_type list<T>::size() const {
  return size_;
}

template <typename T>
typename list<T>::size_type list<T>::max_size() const {
  return std::numeric_limits<size_type>::max();
}

template <typename T>
typename list<T>::const_reference list<T>::front() {
  if (empty()) throw std::out_of_range("List is empty");
  return front_->data;
}

template <typename T>
typename list<T>::const_reference list<T>::back() {
  if (empty()) throw std::out_of_range("List is empty");
  return back_->data;
}

template <typename T>
typename list<T>::iterator list<T>::begin() {
  return iterator(front_);
}

template <typename T>
typename list<T>::iterator list<T>::end() {
  return iterator(nullptr);
}

template <typename T>
typename list<T>::const_iterator list<T>::cbegin() const {
  return const_iterator(front_);
}

template <typename T>
typename list<T>::const_iterator list<T>::cend() const {
  return const_iterator(nullptr);
}

template <typename T>
void list<T>::clear() {
  free_memory();
}

template <typename T>
typename list<T>::iterator list<T>::insert(iterator pos,
                                           const_reference value) {
  Node* new_node = new Node(value);
  Node* current = pos.get_ptr();
  if (!current) {
    push_back(value);
    return iterator(back_);
  }
  new_node->next = current;
  new_node->prev = current->prev;
  if (current->prev) {
    current->prev->next = new_node;
  } else {
    front_ = new_node;
  }
  current->prev = new_node;
  ++size_;
  return iterator(new_node);
}

template <typename T>
void list<T>::erase(iterator pos) {
  Node* current = pos.get_ptr();
  if (!current) {
    throw std::out_of_range("Iterator is out of range");
  }
  if (current->prev) {
    current->prev->next = current->next;
  } else {
    front_ = current->next;
  }
  if (current->next) {
    current->next->prev = current->prev;
  } else {
    back_ = current->prev;
  }
  delete current;
  --size_;
}

template <typename T>
void list<T>::push_back(const_reference value) {
  Node* new_node = new Node(value);
  if (empty()) {
    front_ = back_ = new_node;
  } else {
    back_->next = new_node;
    new_node->prev = back_;
    back_ = new_node;
  }
  ++size_;
}

template <typename T>
void list<T>::push_front(const_reference value) {
  Node* new_node = new Node(value);
  if (empty()) {
    front_ = back_ = new_node;
  } else {
    new_node->next = front_;
    front_->prev = new_node;
    front_ = new_node;
  }
  ++size_;
}

template <typename T>
void list<T>::pop_back() {
  if (empty()) throw std::out_of_range("List is empty");
  Node* temp = back_;
  if (front_ == back_) {
    front_ = back_ = nullptr;
  } else {
    back_ = back_->prev;
    back_->next = nullptr;
  }
  delete temp;
  --size_;
}

template <typename T>
void list<T>::pop_front() {
  if (empty()) throw std::out_of_range("List is empty");
  Node* temp = front_;
  if (front_ == back_) {
    front_ = back_ = nullptr;
  } else {
    front_ = front_->next;
    front_->prev = nullptr;
  }
  delete temp;
  --size_;
}

template <typename T>
void list<T>::swap(list& other) {
  std::swap(front_, other.front_);
  std::swap(back_, other.back_);
  std::swap(size_, other.size_);
}

template <typename T>
void list<T>::merge(list& other) {
  if (this == &other) return;
  Iterator it1 = begin();
  Iterator it2 = other.begin();
  while (it2 != other.end()) {
    if (it1 == end() || *it2 < *it1) {
      insert(it1, *it2);
      ++it2;
      other.pop_front();
    } else {
      ++it1;
    }
  }
}

template <typename T>
void list<T>::splice(const_iterator pos, list& other) {
  for (auto it = other.begin(); it != other.end(); ++it) {
    insert(Iterator(pos.ptr_), *it);
  }
  other.clear();
}

template <typename T>
void list<T>::reverse() {
  Node* current = front_;
  Node* temp = nullptr;
  while (current) {
    temp = current->prev;
    current->prev = current->next;
    current->next = temp;
    current = current->prev;
  }
  std::swap(front_, back_);
}

template <typename T>
void list<T>::unique() {
  if (empty()) return;
  Node* current = front_;
  while (current && current->next) {
    if (current->data == current->next->data) {
      Node* to_delete = current->next;
      current->next = to_delete->next;
      if (to_delete->next) {
        to_delete->next->prev = current;
      } else {
        back_ = current;
      }
      delete to_delete;
      --size_;
    } else {
      current = current->next;
    }
  }
}

template <typename T>
void list<T>::sort() {
  if (size_ < 2) return;
  bool swapped;
  do {
    swapped = false;
    Node* current = front_;
    while (current && current->next) {
      if (current->data > current->next->data) {
        std::swap(current->data, current->next->data);
        swapped = true;
      }
      current = current->next;
    }
  } while (swapped);
}

// bonus part
template <typename T>
template <typename... Args>
typename list<T>::iterator list<T>::insert_many(const_iterator pos,
                                                Args&&... args) {
  iterator it(pos.get_ptr());
  for (auto&& value : {T(std::forward<Args>(args))...}) {
    it = insert(it, value);
    ++it;
  }
  return --it;
}

template <typename T>
template <typename... Args>
void list<T>::insert_many_back(Args&&... args) {
  (push_back(std::forward<Args>(args)), ...);
}

template <typename T>
template <typename... Args>
void list<T>::insert_many_front(Args&&... args) {
  auto insert_one = [this](const T& value) { push_front(value); };
  (insert_one(args), ...);
}

}  // namespace s21

#endif
