#ifndef S21_VECTOR_H
#define S21_VECTOR_H

#include <cstddef>
#include <initializer_list>
#include <limits>

namespace s21 {

template <typename T>
class vector {
 public:
  // member types
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using iterator = T *;
  using const_iterator = const T *;
  using size_type = std::size_t;
  // constructors
  vector();
  explicit vector(size_type n);
  vector(std::initializer_list<value_type> const &items);
  vector(const vector &v);
  vector(vector &&v) noexcept;
  // destructor
  ~vector();
  // operator overload
  vector &operator=(vector &&v) noexcept;
  // element accessors
  reference at(size_type pos);
  reference operator[](size_type pos);
  const_reference front();
  const_reference back();
  T *data();
  // iterators
  iterator begin();
  iterator end();
  // capacity methods
  bool empty();
  size_type size();
  size_type max_size();
  void reserve(size_type size);
  size_type capacity();
  void shrink_to_fit();
  // modifiers
  void clear();
  iterator insert(iterator pos, const_reference value);
  void erase(iterator pos);
  void push_back(const_reference value);
  void pop_back();
  void swap(vector &other);
  // bonus
  template <typename... Args>
  iterator insert_many(const_iterator pos, Args &&...args);
  template <typename... Args>
  void insert_many_back(Args &&...args);

 private:
  size_type size_;
  size_type capacity_;
  value_type *data_;
};
// constructor definitions
template <typename T>
vector<T>::vector() : size_(0U), capacity_(0U), data_(nullptr) {}

template <typename T>
vector<T>::vector(size_type n)
    : size_(n), capacity_(n), data_(new value_type[n]) {
  if (data_ == nullptr) {
    throw std::bad_alloc();
  }
  for (size_type i = 0; i < n; ++i) {
    data_[i] = T();
  }
};

template <typename T>
vector<T>::vector(std::initializer_list<value_type> const &items) {
  size_ = items.size();
  capacity_ = items.size();
  data_ = new value_type[items.size()];
  size_type i = 0;
  for (auto it = items.begin(); it != items.end(); ++it) {
    data_[i] = *it;
    i++;
  }
};

template <typename T>
vector<T>::vector(const vector &v)
    : size_(v.size_),
      capacity_(v.capacity_),
      data_(new value_type[v.capacity_]) {
  for (size_type i = 0; i < size_; ++i) {
    data_[i] = v.data_[i];
  }
};

template <typename T>
vector<T>::vector(vector &&v) noexcept
    : size_(v.size_), capacity_(v.capacity_), data_(v.data_) {
  v.data_ = nullptr;
  v.size_ = 0;
  v.capacity_ = 0;
};
// destructor definition
template <typename T>
vector<T>::~vector() {
  delete[] data_;
  data_ = nullptr;
  size_ = 0;
  capacity_ = 0;
}
// operator overload definition
template <typename T>
vector<T> &vector<T>::operator=(vector &&v) noexcept {
  if (this != &v) {
    delete[] data_;
    data_ = v.data_;
    size_ = v.size_;
    capacity_ = v.capacity_;
    v.data_ = nullptr;
    v.size_ = 0;
    v.capacity_ = 0;
  }
  return *this;
};
// element accessor definitions
template <typename T>
typename vector<T>::reference vector<T>::at(size_type pos) {
  if (pos >= size_) {
    throw std::out_of_range("Index out of range");
  }
  return data_[pos];
}

template <typename T>
typename vector<T>::reference vector<T>::operator[](size_type pos) {
  return data_[pos];
}

template <typename T>
typename vector<T>::const_reference vector<T>::front() {
  return data_[0];
}

template <typename T>
typename vector<T>::const_reference vector<T>::back() {
  return data_[size_ - 1];
}

template <typename T>
T *vector<T>::data() {
  return data_;
}
// iterator definitions
template <typename T>
typename vector<T>::iterator vector<T>::begin() {
  return data_;
}

template <typename T>
typename vector<T>::iterator vector<T>::end() {
  return data_ + size_;
}
// definitions of capacity methods
template <typename T>
bool vector<T>::empty() {
  return size_ == 0;
}

template <typename T>
typename vector<T>::size_type vector<T>::size() {
  return size_;
}

template <typename T>
typename vector<T>::size_type vector<T>::max_size() {
  return std::numeric_limits<size_type>::max() / sizeof(value_type);
}

template <typename T>
void vector<T>::reserve(size_type size) {
  if (size > max_size()) {
    throw std::length_error("Can't allocate memory of this size");
  }
  if (size > capacity_) {
    vector<value_type> temp(size);
    for (size_type i = 0; i < size_; ++i) {
      temp.data_[i] = data_[i];
    }
    temp.size_ = size_;
    *this = std::move(temp);
  }
}

template <typename T>
typename vector<T>::size_type vector<T>::capacity() {
  return capacity_;
}

template <typename T>
void vector<T>::shrink_to_fit() {
  if (size_ < capacity_) {
    vector<value_type> temp(size_);
    for (size_type i = 0; i < size_; ++i) {
      temp.data_[i] = data_[i];
    }
    *this = std::move(temp);
  }
}
// definitions of modification methods
template <typename T>
void vector<T>::clear() {
  delete[] data_;
  data_ = nullptr;
  size_ = 0;
  capacity_ = 0;
}

template <typename T>
typename vector<T>::iterator vector<T>::insert(iterator pos,
                                               const_reference value) {
  vector<value_type> temp(size_ + 1);
  size_type j = 0, position = pos - this->begin();
  for (size_type i = 0; i < temp.size_; ++i) {
    if (i == position) {
      temp.data_[i] = value;
    } else {
      temp.data_[i] = data_[j];
      j++;
    }
  }
  *this = std::move(temp);
  return data_ + position;
}

template <typename T>
void vector<T>::erase(iterator pos) {
  vector<value_type> temp(size_ - 1);
  size_type j = 0, position = pos - this->begin();
  for (size_type i = 0; i < size_; ++i) {
    if (i != position) {
      temp.data_[j] = data_[i];
      j++;
    }
  }
  *this = std::move(temp);
}

template <typename T>
void vector<T>::push_back(const_reference value) {
  if (size_ < capacity_) {
    data_[size_] = value;
    size_++;
  } else {
    size_type new_cap = 0;
    capacity_ == 0 ? new_cap = 1 : new_cap = capacity_ * 2;
    vector<value_type> temp(new_cap);
    for (size_type i = 0; i < size_; ++i) {
      temp.data_[i] = data_[i];
    }
    temp.data_[size_] = value;
    temp.size_ = size_ + 1;
    *this = std::move(temp);
  }
}

template <typename T>
void vector<T>::pop_back() {
  if (size_ > 0) {
    --size_;
  }
}

template <typename T>
void vector<T>::swap(vector &other) {
  value_type *temp_data = data_;
  size_type temp_size = size_;
  size_type temp_capacity = capacity_;
  data_ = other.data_;
  size_ = other.size_;
  capacity_ = other.capacity_;
  other.data_ = temp_data;
  other.size_ = temp_size;
  other.capacity_ = temp_capacity;
}
// bonus
template <typename T>
template <typename... Args>
typename vector<T>::iterator vector<T>::insert_many(const_iterator pos,
                                                    Args &&...args) {
  vector<value_type> temp{args...};
  iterator curr_pos = begin() + (pos - begin());
  iterator start = curr_pos;
  for (size_t i = 0; i < temp.size(); ++i) {
    curr_pos = insert(curr_pos, temp[i]);
    ++curr_pos;
  }
  return start;
}

template <typename T>
template <typename... Args>
void vector<T>::insert_many_back(Args &&...args) {
  insert_many(end(), std::forward<Args>(args)...);
}
};  // namespace s21

#endif
