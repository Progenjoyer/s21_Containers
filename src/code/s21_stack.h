#ifndef SRC_CONTAINERS_STACK_H_
#define SRC_CONTAINERS_STACK_H_

#include "./s21_list2.h"

namespace s21 {

template <typename T, typename Container = list2<T>>
class stack {
 private:
  Container c;

 public:
  using value_type = typename Container::value_type;
  using reference = typename Container::reference;
  using const_reference = typename Container::const_reference;
  using size_type = typename Container::size_type;

  stack() : c{Container()} {}
  stack(std::initializer_list<value_type> const &items);
  stack(const Container &s);
  stack(Container &&s) noexcept;
  stack(const stack &other);
  stack(stack &&other) noexcept;
  ~stack() {}

  stack &operator=(stack &&s);

  const_reference top() const;

  bool empty() const;
  size_type size();

  void push(const_reference value);
  void push(value_type &&value);
  void pop();
  void swap(stack &other) noexcept;

  template <class... Args>
  void insert_many(Args &&...args);
};

// Constructors -----------------------------------------------------
template <typename T, typename Container>
stack<T, Container>::stack(const Container &s) : c(s) {}

template <typename T, typename Container>
stack<T, Container>::stack(std::initializer_list<value_type> const &items)
    : c(items) {}

template <typename T, typename Container>
stack<T, Container>::stack(Container &&other) noexcept : c(std::move(other)) {}

template <typename T, typename Container>
stack<T, Container>::stack(stack &&other) noexcept : c(std::move(other.c)) {}

template <typename T, typename Container>
stack<T, Container>::stack(const stack &other) : c(other.c) {}

// Operator = ------------------------------------------------------
template <typename value_type, typename Container>
auto stack<value_type, Container>::operator=(stack &&s) -> stack & {
  swap(s);

  return *this;
}

// accessor top() ---------------------------------------------------
template <typename value_type, typename Container>
auto stack<value_type, Container>::top() const -> const_reference {
  return c.back();
}

// ------------------------------------------------------------------
template <typename value_type, typename Container>
bool stack<value_type, Container>::empty() const {
  return c.empty();
}

template <typename value_type, typename Container>
auto stack<value_type, Container>::size() -> size_type {
  return c.size();
}

// modificators -----------------------------------------------------
template <typename value_type, typename Container>
void stack<value_type, Container>::push(const_reference value) {
  c.push_back(value);
}

template <typename value_type, typename Container>
void stack<value_type, Container>::push(value_type &&value) {
  c.push_back(std::move(value));
}

template <typename value_type, typename Container>
void stack<value_type, Container>::pop() {
  c.pop_back();
}

template <typename value_type, typename Container>
void stack<value_type, Container>::swap(stack &other) noexcept {
  std::swap(c, other.c);
}

// additionally - insert_many ---------------------------------------
template <typename value_type, typename Container>
template <class... Args>
void stack<value_type, Container>::insert_many(Args &&...args) {
  c.insert_many_back(std::forward<Args>(args)...);
}

}  // namespace s21

#endif  // SRC_CONTAINERS_STACK_H_
