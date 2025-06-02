#ifndef S21_LIST_H
#define S21_LIST_H

#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <limits>

namespace s21 {

template <typename T>
class list {
 private:
  struct Node {
    T data;
    Node* next;
    Node* prev;
    Node(const T& val) : data(val), next(nullptr), prev(nullptr) {}
  };

  Node* front_;
  Node* back_;
  std::size_t size_;

  void copy_list(const list& other);
  void move_list(list&& other);
  void free_memory();

 public:
  class Iterator;
  class Const_iterator;

  // Переопределение типов(materials)
  using value_type = T;
  using reference = T&;
  using const_reference = const T&;
  using size_type = std::size_t;
  using iterator = Iterator;
  using const_iterator = Const_iterator;

  list();
  list(size_type n);
  list(const list& other);
  list(list&& other);
  list(std::initializer_list<value_type> init_list);
  ~list();

  list& operator=(const list& other);  // копирующий оператор присваивания
  list& operator=(list&& other);  // оператор перемещения

  const_reference front();
  const_reference back();

  bool empty() const;
  size_type size() const;
  size_type max_size() const;

  void clear();
  iterator insert(iterator pos, const_reference value);
  void erase(iterator pos);
  void push_back(const_reference value);
  void pop_back();
  void push_front(const_reference value);
  void pop_front();
  void swap(list& other);
  void merge(list& other);
  void splice(const_iterator pos, list& other);
  void reverse();
  void unique();
  void sort();

  // bonus methods
  template <typename... Args>
  iterator insert_many(const_iterator pos, Args&&... args);
  template <typename... Args>
  void insert_many_back(Args&&... args);
  template <typename... Args>
  void insert_many_front(Args&&... args);
  // end of bonus

  iterator begin();
  iterator end();
  const_iterator cbegin() const;
  const_iterator cend() const;

  class Iterator {
   public:
    Iterator(Node* ptr = nullptr) : ptr_(ptr) {}

    reference operator*() const { return ptr_->data; }

    Iterator& operator++() {
      if (ptr_) ptr_ = ptr_->next;
      return *this;
    }

    Iterator& operator--() {
      if (ptr_) ptr_ = ptr_->prev;
      return *this;
    }

    bool operator==(const Iterator& other) const { return ptr_ == other.ptr_; }
    bool operator!=(const Iterator& other) const { return ptr_ != other.ptr_; }

    Node* get_ptr() const { return ptr_; }
    void set_ptr(Node* ptr) { ptr_ = ptr; }

   protected:
    Node* ptr_;
  };

  class Const_iterator : public Iterator {
   public:
    Const_iterator(Node* ptr = nullptr) : Iterator(ptr) {}
    Const_iterator(const Iterator& it) : Iterator(it) {}
    const_reference operator*() const { return this->ptr_->data; }
    Node* get_ptr() const noexcept { return this->ptr_; }
  };
};

}  // namespace s21
#include "s21_list-inl.h"

#endif  // S21_LIST_H_
