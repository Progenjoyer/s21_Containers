#ifndef SRC_CONTAINERS_LIST_H_
#define SRC_CONTAINERS_LIST_H_

#include <iostream>
#include <limits>

// Declarations ==============================================================

namespace s21 {

template <typename T>
class list2 {
  // Iterators - inner friend classes
  class ListIterator;
  class ListConstIterator;

 public:
  // Aliases
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using iterator = ListIterator;
  using const_iterator = ListConstIterator;
  using size_type = std::size_t;
  using pointer = T *;
  using const_pointer = const T *;

 private:
  struct Element;

  Element *first_{nullptr};
  Element *last_{nullptr};
  size_type size_{0};

 public:
  list2() = default;
  list2(size_type n);
  list2(std::initializer_list<value_type> const &items);
  list2(const list2 &l);
  list2(list2 &&l);

  ~list2();

  list2 &operator=(list2 &&l) noexcept;
  list2 &operator=(const list2 &l);

  const_reference front() const;
  const_reference back() const;

  iterator begin();
  iterator end();
  const_iterator cbegin() const;
  const_iterator cend() const;

  bool empty() const noexcept;
  size_type size() const;
  size_type max_size() const;

  void clear() noexcept;
  iterator insert(const_iterator pos, const_reference value);
  iterator erase(const_iterator pos);
  void push_back(const_reference value) noexcept;
  void pop_back() noexcept;
  void push_front(const_reference value);
  void pop_front();
  void swap(list2 &other);
  void merge(list2 &other);
  void splice(const_iterator pos, list2 &other);
  void reverse();
  void unique();
  void sort();

  // additionally - insert many
  template <typename... Args>
  iterator insert_many(const_iterator pos, Args &&...args);

  template <typename... Args>
  reference insert_many_front(Args &&...args);

  template <class... Args>
  reference insert_many_back(Args &&...args);

  bool operator==(const list2 &l) const;
  void print() const;

 private:
  void list_copy(const list2 &l);
  void quick_sort(Element *left, Element *right);
  Element *partition(Element *left, Element *right);
};

template <typename value_type>
struct list2<value_type>::Element {
  friend class list2;

  value_type data;
  Element *prev;
  Element *next;

  Element(const_reference val) : data{val}, prev{nullptr}, next{nullptr} {}
};

// ListIterator - iterator class for linked list.
template <typename value_type>
class list2<value_type>::ListIterator {
 private:
  Element *element_ptr{nullptr};

 public:
  friend class list2;

  ListIterator() = default;
  ListIterator(Element *element) : element_ptr{element} {}

  reference operator*();
  pointer operator->();
  ListIterator &operator++();
  ListIterator operator++(int);
  ListIterator &operator--();
  ListIterator operator--(int);
  bool operator==(const ListIterator &other) const;
  bool operator!=(const ListIterator &other) const;

  operator const_iterator() const noexcept {
    return const_iterator{element_ptr};
  }
};

// ListConstIterator - iterator class for constant list
template <typename value_type>
class list2<value_type>::ListConstIterator {
 private:
  Element *element_ptr{nullptr};

 public:
  friend class list2;

  ListConstIterator() noexcept = default;
  ListConstIterator(Element *element) : element_ptr{element} {}

  const_reference operator*() const;
  const_pointer operator->() const;
  ListConstIterator &operator++();
  ListConstIterator operator++(int);
  ListConstIterator &operator--();
  ListConstIterator operator--(int);
  bool operator==(const ListConstIterator &other) const;
  bool operator!=(const ListConstIterator &other) const;
};

// Definitions ===============================================================

// ListIterator definitons ---------------------------------------------------

template <typename value_type>
auto list2<value_type>::ListIterator::operator*() -> reference {
  return element_ptr->data;
}

template <typename value_type>
auto list2<value_type>::ListIterator::operator->() -> pointer {
  return &(element_ptr->data);
}

template <typename value_type>
auto list2<value_type>::ListIterator::operator++() -> ListIterator & {
  element_ptr = element_ptr->next;

  return *this;
}

template <typename value_type>
auto list2<value_type>::ListIterator::operator++(int) -> ListIterator {
  ListIterator temp(*this);
  ++(*this);

  return temp;
}

template <typename value_type>
auto list2<value_type>::ListIterator::operator--() -> ListIterator & {
  element_ptr = element_ptr->prev;

  return *this;
}

template <typename value_type>
auto list2<value_type>::ListIterator::operator--(int) -> ListIterator {
  ListIterator temp(*this);
  --(*this);

  return temp;
}

template <typename value_type>
bool list2<value_type>::ListIterator::operator==(
    const ListIterator &other) const {
  return element_ptr == other.element_ptr;
}

template <typename value_type>
bool list2<value_type>::ListIterator::operator!=(
    const ListIterator &other) const {
  return !(*this == other);
}

// const_ListIterator definitons -----------------------------------------------

template <typename value_type>
auto list2<value_type>::ListConstIterator::operator*() const
    -> const_reference {
  return element_ptr->data;
}

template <typename value_type>
auto list2<value_type>::ListConstIterator::operator->() const -> const_pointer {
  return &(element_ptr->data);
}

template <typename value_type>
auto list2<value_type>::ListConstIterator::operator++() -> ListConstIterator & {
  element_ptr = element_ptr->next;

  return (*this);
}

template <typename value_type>
auto list2<value_type>::ListConstIterator::operator++(int)
    -> ListConstIterator {
  ListConstIterator temp(*this);
  ++(*this);

  return temp;
}

template <typename value_type>
auto list2<value_type>::ListConstIterator::operator--() -> ListConstIterator & {
  element_ptr = element_ptr->prev;

  return (*this);
}

template <typename value_type>
auto list2<value_type>::ListConstIterator::operator--(int)
    -> ListConstIterator {
  ListConstIterator temp(*this);
  --(*this);

  return temp;
}

template <typename value_type>
bool list2<value_type>::ListConstIterator::operator==(
    const ListConstIterator &other) const {
  return element_ptr == other.element_ptr;
}

template <typename value_type>
bool list2<value_type>::ListConstIterator::operator!=(
    const ListConstIterator &other) const {
  return !(*this == other);
}

// List definitons -------------------------------------------------------------

// List constructors -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -
template <typename value_type>
list2<value_type>::list2(size_type n) {
  for (size_type i = 0; i < n; i++) {
    push_back(value_type());
  }
}

template <typename value_type>
list2<value_type>::list2(std::initializer_list<value_type> const &items) {
  for (const value_type &item : items) {
    push_back(item);
  }
}

template <typename value_type>
list2<value_type>::list2(const list2 &l)
    : first_{nullptr}, last_{nullptr}, size_{0} {
  list_copy(l);
}

template <typename value_type>
list2<value_type>::list2(list2 &&l)
    : first_{l.first_}, last_{l.last_}, size_{l.size_} {
  l.first_ = nullptr;
  l.last_ = nullptr;
  l.size_ = 0;
}

// Destructor
template <typename value_type>
list2<value_type>::~list2() {
  clear();
}

//  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -

template <typename value_type>
auto list2<value_type>::operator=(const list2 &l) -> list2 & {
  if (this != l) {
    clear();
    list_copy(l);
  }

  return *this;
}

template <typename value_type>
auto list2<value_type>::operator=(list2 &&l) noexcept -> list2 & {
  if (this != &l) {
    clear();
    first_ = l.first_;
    last_ = l.last_;
    size_ = l.size_;

    l.first_ = nullptr;
    l.last_ = nullptr;
    l.size_ = 0;
  }

  return std::move(*this);
}

template <typename value_type>
bool list2<value_type>::operator==(const list2 &l) const {
  if (size_ != l.size_) {
    return false;
  }

  Element *current_1 = first_;
  Element *current_2 = l.first_;

  while (current_1 && current_2) {
    if (current_1->data != current_2->data) {
      return false;
    }

    current_1 = current_1->next;
    current_2 = current_2->next;
  }

  return true;
}

//  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -

template <typename value_type>
auto list2<value_type>::front() const -> const_reference {
  if (empty()) {
    throw std::out_of_range("list is empty");
  }

  return first_->data;
}

template <typename value_type>
auto list2<value_type>::back() const -> const_reference {
  if (empty()) {
    throw std::out_of_range("list is empty");
  }

  return last_->data;
}

template <typename value_type>
auto list2<value_type>::begin() -> iterator {
  return empty() ? iterator{nullptr} : iterator{first_};
}

template <typename value_type>
auto list2<value_type>::end() -> iterator {
  return iterator{nullptr};
}

template <typename value_type>
auto list2<value_type>::cbegin() const -> const_iterator {
  return empty() ? const_iterator{nullptr} : const_iterator{first_};
}

template <typename value_type>
auto list2<value_type>::cend() const -> const_iterator {
  return const_iterator{nullptr};
}

//  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -

template <typename value_type>
bool list2<value_type>::empty() const noexcept {
  return size_ == 0;
}

template <typename value_type>
auto list2<value_type>::size() const -> size_type {
  return size_;
}

template <typename value_type>
auto list2<value_type>::max_size() const -> size_type {
  return std::numeric_limits<size_type>::max();
}

template <typename value_type>
void list2<value_type>::clear() noexcept {
  while (!empty()) {
    pop_back();
  }
}

//  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -

template <typename value_type>
auto list2<value_type>::insert(const_iterator pos,
                               const_reference value) -> iterator {
  Element *new_element = new Element(value);

  if (!pos.element_ptr) {
    new_element->prev = last_;

    if (last_) {
      last_->next = new_element;
    } else {
      first_ = new_element;
    }

    last_ = new_element;

  } else {
    new_element->prev = pos.element_ptr->prev;
    new_element->next = pos.element_ptr;

    if (pos.element_ptr->prev) {
      pos.element_ptr->prev->next = new_element;
    } else {
      first_ = new_element;
    }

    pos.element_ptr->prev = new_element;
  }

  ++size_;

  return iterator(new_element);
}

template <typename value_type>
auto list2<value_type>::erase(const_iterator pos) -> iterator {
  if ((pos != end()) && (!empty())) {
    Element *element = pos.element_ptr;
    iterator next_it = iterator(element->next);

    if (element == first_) {
      first_ = element->next;
    } else if (element == last_) {
      last_ = element->prev;
      last_->next = nullptr;
    } else {
      element->next->prev = element->prev;
      element->prev->next = element->next;
    }

    delete element;
    --size_;

    return next_it;
  }

  return end();
}

template <typename value_type>
void list2<value_type>::push_back(const_reference value) noexcept {
  Element *new_element = new Element{value};

  if (!first_) {
    first_ = new_element;
    last_ = new_element;
  } else {
    last_->next = new_element;
    new_element->prev = last_;
    last_ = new_element;
  }

  ++size_;
}

template <typename value_type>
void list2<value_type>::pop_back() noexcept {
  if (empty()) {
    std::cerr << "list is empty" << std::endl;
  } else {
    if (size_ == 1) {
      delete first_;
      first_ = nullptr;
      last_ = nullptr;
    } else {
      Element *prev = last_->prev;
      delete last_;
      last_ = prev;
      last_->next = nullptr;
    }

    size_--;
  }
}

template <typename value_type>
void list2<value_type>::push_front(const_reference value) {
  Element *new_element = new Element(value);

  if (empty()) {
    first_ = new_element;
    last_ = new_element;
  } else {
    new_element->next = first_;
    first_->prev = new_element;
    first_ = new_element;
  }

  ++size_;
}

template <typename value_type>
void list2<value_type>::pop_front() {
  if (first_) {
    Element *old_head = first_;
    first_ = first_->next;

    if (first_) {
      first_->prev = nullptr;
    } else {
      last_ = nullptr;
    }

    delete old_head;
    --size_;
  }
}

template <typename value_type>
void list2<value_type>::swap(list2 &other) {
  std::swap(first_, other.first_);
  std::swap(last_, other.last_);
  std::swap(size_, other.size_);
}

template <typename value_type>
void list2<value_type>::merge(list2 &other) {
  auto iter = begin();
  auto iter2 = other.begin();

  while (iter != end() && iter2 != other.end()) {
    if (*iter2 < *iter) {
      insert(iter, std::move(*iter2));
      iter2 = other.erase(iter2);
    } else {
      ++iter;
    }
  }

  while (iter2 != other.end()) {
    push_back(std::move(*iter2));
    iter2 = other.erase(iter2);
  }
}

// splice - transfers elements from list other starting from pos
template <typename value_type>
void list2<value_type>::splice(const_iterator pos, list2 &other) {
  if (this == &other || other.empty()) {
    return;
  }

  if (empty()) {
    swap(other);
  } else {
    auto pos_element = pos.element_ptr;
    auto first_other = other.first_;
    auto last_other = other.last_;

    if (pos_element == first_) {
      first_ = first_other;
    } else {
      pos_element->prev->next = first_other;
      first_other->prev = pos_element->prev;
    }

    last_other->next = pos_element;
    pos_element->prev = last_other;

    other.first_ = nullptr;
    other.last_ = nullptr;

    size_ += other.size_;
    other.size_ = 0;
  }
}

template <typename value_type>
void list2<value_type>::reverse() {
  if (size_ < 2) {
    return;
  }

  Element *current = first_;
  Element *next_element = nullptr;
  Element *prev_element = nullptr;

  while (current != nullptr) {
    next_element = current->next;
    current->next = prev_element;
    current->prev = next_element;
    prev_element = current;
    current = next_element;
  }

  last_ = first_;
  first_ = prev_element;
}

template <typename value_type>
void list2<value_type>::unique() {
  if (empty() || !first_->next) {
    return;
  }

  Element *current = first_;

  while (current && current->next) {
    if (current->data == current->next->data) {
      Element *element = current->next;
      current->next = element->next;

      if (element->next) {
        element->next->prev = current;
      } else {
        last_ = current;
      }

      delete element;
      --size_;
    } else {
      current = current->next;
    }
  }
}

template <typename value_type>
void list2<value_type>::sort() {
  if (size_ > 1) {
    quick_sort(first_, last_);
  }
}

// additionally - insert many  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -
// -  -
template <typename value_type>
template <typename... Args>
auto list2<value_type>::insert_many(const_iterator pos,
                                    Args &&...args) -> iterator {
  Element *new_element = new Element(value_type{std::forward<Args>(args)...});

  Element *current = pos.element_ptr;

  if (!current) {
    if (!last_) {
      first_ = last_ = new_element;
    } else {
      new_element->prev = last_;
      last_->next = new_element;
      last_ = new_element;
    }
  } else {
    new_element->next = current;
    new_element->prev = current->prev;

    if (current->prev) {
      current->prev->next = new_element;
    } else {
      first_ = new_element;
    }
    current->prev = new_element;
  }

  ++size_;

  return iterator(new_element);
}

template <typename value_type>
template <typename... Args>
auto list2<value_type>::insert_many_front(Args &&...args) -> reference {
  Element *new_element = new Element{value_type{std::forward<Args>(args)...}};

  if (!first_) {
    first_ = last_ = new_element;
  } else {
    new_element->next = first_;
    first_->prev = new_element;
    first_ = new_element;
  }

  ++size_;

  return new_element->data;
}

template <typename value_type>
template <typename... Args>
auto list2<value_type>::insert_many_back(Args &&...args) -> reference {
  Element *new_element = new Element{value_type{std::forward<Args>(args)...}};

  if (!last_) {
    first_ = last_ = new_element;
  } else {
    new_element->prev = last_;
    last_->next = new_element;
    last_ = new_element;
  }

  ++size_;

  return new_element->data;
}

// private methhods  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -
// -  -
template <typename value_type>
void list2<value_type>::list_copy(const list2 &l) {
  Element *current = l.first_;

  while (current) {
    push_back(current->data);
    current = current->next;
  }
}

template <typename value_type>
void list2<value_type>::quick_sort(Element *left, Element *right) {
  if (!left || !right) return;
  if (left != right && left != right->next) {
    Element *p = partition(left, right);
    quick_sort(left, p->prev);
    quick_sort(p->next, right);
  }
}

// function partition for quick sort
template <typename value_type>
auto list2<value_type>::partition(Element *left, Element *right) -> Element * {
  value_type pivot_value = right->data;
  Element *i = left->prev;

  for (Element *j = left; j != right; j = j->next) {
    if (j->data <= pivot_value) {
      i = (i == nullptr) ? left : i->next;
      std::swap(i->data, j->data);
    }
  }

  i = (i == nullptr) ? left : i->next;
  std::swap(i->data, right->data);

  return i;
}

// additionally - print list  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -  -
// -  -  -
template <typename value_type>
void list2<value_type>::print() const {
  for (auto iter = cbegin(); iter != cend(); ++iter) {
    std::cout << *iter << " ";
  }
  std::cout << std::endl;
}

}  // namespace s21

#endif  // SRC_CONTAINERS_LIST_H_
