#include <vector>

#include "./main_test.h"

using s21_vector = s21::vector2<int>;
using s21_iterator = s21::vector2<int>::const_iterator;

using std_vector = std::vector<int>;
using std_iterator = std::vector<int>::const_iterator;

TEST(vector2_test, constructor01) {
  s21_vector::size_type size{5};
  s21_vector s21_v(size);
  std_vector std_v(size);

  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());
}

TEST(vector2_test, constructor02_initlist) {
  s21_vector::size_type size{5}, count{};
  s21_vector s21_v({11, 22, 33, 44, 55});
  std_vector std_v({11, 22, 33, 44, 55});

  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());

  for (; count < size; count++) {
    EXPECT_TRUE(s21_v[count] == std_v[count]);
  }
}

TEST(vector2_test, constructor03) {
  s21_vector::size_type size{5}, count{};
  s21_vector v({11, 22, 33, 44, 55});
  s21_vector copy{v};

  EXPECT_TRUE(v.size() == copy.size());
  EXPECT_TRUE(v.capacity() == copy.capacity());

  for (; count < size; count++) {
    EXPECT_TRUE(v.at(count) == copy.at(count));
  }
}

TEST(vector2_test, constructor04) {
  s21_vector::size_type size{5}, count{};
  int arr[]{11, 22, 33, 44, 55};
  s21_vector v({11, 22, 33, 44, 55});
  s21_vector moved = std::move(v);

  EXPECT_TRUE(moved.size() == size);
  EXPECT_TRUE(moved.capacity() == size);
  EXPECT_TRUE(!v.size());
  EXPECT_TRUE(!v.capacity());

  for (; count < size; count++) {
    EXPECT_TRUE(moved[count] == arr[count]);
  }
}

TEST(vector2_test, access_iterator) {
  s21_vector v({11, 22, 33, 44, 55});

  EXPECT_TRUE(*v.cbegin() == 11);
  EXPECT_TRUE(*(v.cend() - 1) == 55);
}

TEST(vector2_test, at) {
  s21_vector v({11, 22, 33, 44, 55});

  EXPECT_THROW(v.at(7), std::out_of_range);
}

TEST(vector2_test, empty) {
  s21_vector v;

  EXPECT_TRUE(v.empty());

  v.insert(v.cbegin(), 1);

  EXPECT_FALSE(v.empty());
}

TEST(vector2_test, maxsize) {
  s21_vector s21_v;
  std_vector std_v;

  EXPECT_TRUE(s21_v.max_size() == std_v.max_size());
}

TEST(vector2_test, reserve01) {
  s21_vector s21_v;
  std_vector std_v;

  s21_v.reserve(5);
  std_v.reserve(5);

  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());
}

TEST(vector2_test, reserve02) {
  s21_vector s21_v{1, 2, 3, 4, 5};
  std_vector std_v{1, 2, 3, 4, 5};

  s21_v.reserve(3);
  std_v.reserve(3);

  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());
}

TEST(vector2_test, reserve03) {
  s21_vector s21_v{1, 2, 3, 4, 5};

  EXPECT_THROW(s21_v.reserve(s21_v.max_size() + 1), std::length_error);
}

TEST(vector2_test, shrink_to_fit) {
  s21_vector s21_v{1, 2, 3};
  std_vector std_v{1, 2, 3};

  s21_v.reserve(5);
  std_v.reserve(5);

  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());

  s21_v.shrink_to_fit();
  std_v.shrink_to_fit();

  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());
}

TEST(vector2_test, front_back) {
  s21_vector s21_v{11, 22, 33, 44, 55};
  std_vector std_v{11, 22, 33, 44, 55};

  EXPECT_TRUE(s21_v.front() == std_v.front());
  EXPECT_TRUE(s21_v.back() == std_v.back());
}

TEST(vector2_test, clear) {
  s21_vector s21_v{11, 22, 33, 44, 55};
  std_vector std_v{11, 22, 33, 44, 55};

  s21_v.clear();
  std_v.clear();

  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());
}

TEST(vector2_test, insert01) {
  s21_vector s21_v{11, 22, 33, 44, 55};
  std_vector std_v{11, 22, 33, 44, 55};

  s21_v.insert(s21_v.cbegin() + 2, 100);
  std_v.insert(std_v.cbegin() + 2, 100);

  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());

  for (s21_vector::size_type count{}; count < s21_v.size(); count++) {
    EXPECT_TRUE(s21_v[count] == std_v[count]);
  }
}

TEST(vector2_test, insert02) {
  s21_vector s21_v{11, 22, 33, 44, 55};
  std_vector std_v{11, 22, 33, 44, 55};

  s21_v.insert(s21_v.cbegin() + 2, 111, 12);
  std_v.insert(std_v.cbegin() + 2, 12, 111);

  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());

  for (s21_vector::size_type count{}; count < s21_v.size(); count++) {
    EXPECT_TRUE(s21_v[count] == std_v[count]);
  }
}

TEST(vector2_test, insert03) {
  s21_vector s21_v{11, 22, 33, 44, 55};

  EXPECT_THROW(s21_v.insert(s21_v.cbegin() - 1, 5), std::out_of_range);
  EXPECT_THROW(s21_v.insert(s21_v.cbegin() + s21_v.size() + 1, 5), std::out_of_range);
}

TEST(vector2_test, insert_many_and_emplace_01) {
  s21_vector s21_v{11, 22, 33, 44, 55};
  std_vector std_v{11, 22, 33, 44, 55};

  EXPECT_EQ(*s21_v.insert_many(s21_v.cbegin() + 2, 12), *std_v.emplace(std_v.cbegin() + 2, 12));
  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());

  for (s21_vector::size_type count{}; count < s21_v.size(); count++) {
    EXPECT_TRUE(s21_v[count] == std_v[count]);
  }
}

TEST(vector2_test, insert_many_and_emplace_02_empty) {
  s21_vector s21_v;
  std_vector std_v;

  EXPECT_EQ(*s21_v.insert_many(s21_v.cbegin(), 12), *std_v.emplace(std_v.cbegin(), 12));
  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());

  for (s21_vector::size_type count{}; count < s21_v.size(); count++) {
    EXPECT_TRUE(s21_v[count] == std_v[count]);
  }
}

TEST(vector2_test, insert_many_and_emplace_03) {
  s21_vector s21_v{11, 22, 33, 44, 55};
  std_vector std_v{11, 22, 33, 44, 55};

  EXPECT_EQ(*s21_v.insert_many(s21_v.cend(), 12), *std_v.emplace(std_v.cend(), 12));
  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());

  for (s21_vector::size_type count{}; count < s21_v.size(); count++) {
    EXPECT_TRUE(s21_v[count] == std_v[count]);
  }
}

TEST(vector2_test, insert_many_back_01) {
  s21_vector s21_v{11, 22, 33, 44, 55};
  std_vector std_v{11, 22, 33, 44, 55};

  s21_v.insert_many_back(100);
  std_v.emplace_back(100);

  EXPECT_TRUE(s21_v[5] == std_v[5]);
  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());

  for (s21_vector::size_type count{}; count < s21_v.size(); count++) {
    EXPECT_TRUE(s21_v[count] == std_v[count]);
  }
}

TEST(vector2_test, insert_many_back_02_empty) {
  s21_vector s21_v;
  std_vector std_v;

  s21_v.insert_many_back(100);
  std_v.emplace_back(100);

  EXPECT_TRUE(s21_v[0] == std_v[0]);
  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());

  for (s21_vector::size_type count{}; count < s21_v.size(); count++) {
    EXPECT_TRUE(s21_v[count] == std_v[count]);
  }
}

TEST(vector2_test, erase01) {
  s21_vector s21_v{11, 22, 33, 44, 55};
  std_vector std_v{11, 22, 33, 44, 55};

  s21_v.erase(s21_v.cbegin() + 2, s21_v.cbegin() + 4);
  std_v.erase(std_v.cbegin() + 2, std_v.cbegin() + 4);

  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());

  for (s21_vector::size_type count{}; count < s21_v.size(); count++) {
    EXPECT_TRUE(s21_v[count] == std_v[count]);
  }
}

TEST(vector2_test, erase02) {
  s21_vector s21_v{11, 22, 33, 44, 55};
  std_vector std_v{11, 22, 33, 44, 55};

  s21_v.erase(s21_v.cbegin() + 2);
  std_v.erase(std_v.cbegin() + 2);

  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());

  for (s21_vector::size_type count{}; count < s21_v.size(); count++) {
    EXPECT_TRUE(s21_v[count] == std_v[count]);
  }
}

TEST(vector2_test, erase03) {
  s21_vector s21_v{11, 22, 33, 44, 55};
  std_vector std_v{11, 22, 33, 44, 55};

  s21_v.erase(s21_v.cbegin() + 2, s21_v.cbegin() + 4);
  std_v.erase(std_v.cbegin() + 2, std_v.cbegin() + 4);

  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());

  for (s21_vector::size_type count{}; count < s21_v.size(); count++) {
    EXPECT_TRUE(s21_v[count] == std_v[count]);
  }
}

TEST(vector2_test, erase04) {
  s21_vector s21_v{11, 22, 33, 44, 55};

  EXPECT_THROW(s21_v.erase(s21_v.cbegin() - 1), std::range_error);
  EXPECT_THROW(s21_v.erase(s21_v.cbegin() - s21_v.size() + 1), std::range_error);
  EXPECT_THROW(s21_v.erase(s21_v.cbegin(), s21_v.cend() + 1), std::range_error);
  EXPECT_THROW(s21_v.erase(s21_v.cbegin(), s21_v.cend() - s21_v.size() - 1), std::range_error);
  EXPECT_THROW(s21_v.erase(s21_v.cend(), s21_v.cbegin()), std::range_error);
}

TEST(vector2_test, pushback01) {
  s21_vector s21_v{11, 22, 33, 44, 55};
  std_vector std_v{11, 22, 33, 44, 55};

  s21_v.push_back(123);
  std_v.push_back(123);

  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());

  for (s21_vector::size_type count{}; count < s21_v.size(); count++) {
    EXPECT_TRUE(s21_v[count] == std_v[count]);
  }
}

TEST(vector2_test, pushback02) {
  s21_vector s21_v;
  std_vector std_v;

  for (s21_vector::size_type i = 0; i < 100; i++) {
    s21_v.push_back(i);
    std_v.push_back(i);
  }

  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());

  for (s21_vector::size_type count{}; count < s21_v.size(); count++) {
    EXPECT_TRUE(s21_v[count] == std_v[count]);
  }
}

TEST(vector2_test, pushback03) {
  s21_vector s21_v;
  std_vector std_v;

  s21_v.reserve(25);
  std_v.reserve(25);

  for (s21_vector::size_type i = 0; i < 26; i++) {
    s21_v.push_back(i);
    std_v.push_back(i);
  }

  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());

  for (s21_vector::size_type count{}; count < s21_v.size(); count++) {
    EXPECT_TRUE(s21_v[count] == std_v[count]);
  }
}

TEST(vector2_test, popback01) {
  s21_vector s21_v{11, 22, 33, 44, 55};
  std_vector std_v{11, 22, 33, 44, 55};

  s21_v.pop_back();
  std_v.pop_back();

  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());

  for (s21_vector::size_type count{}; count < s21_v.size(); count++) {
    EXPECT_TRUE(s21_v[count] == std_v[count]);
  }
}

TEST(vector2_test, popback02) {
  s21_vector s21_v{11, 22, 33, 44, 55};
  std_vector std_v{11, 22, 33, 44, 55};

  while (!s21_v.empty()) {
    s21_v.pop_back();
    std_v.pop_back();
  }

  EXPECT_TRUE(s21_v.size() == std_v.size());
  EXPECT_TRUE(s21_v.capacity() == std_v.capacity());
}

TEST(vector2_test, swap01) {
  s21_vector s21_v1{11, 22, 33, 44, 55};
  s21_vector s21_v2{66, 77, 88, 99};
  std_vector std_v1{11, 22, 33, 44, 55};
  std_vector std_v2{66, 77, 88, 99};

  s21_v1.swap(s21_v2);
  std_v1.swap(std_v2);

  EXPECT_TRUE(s21_v1.size() == std_v1.size());
  EXPECT_TRUE(s21_v2.size() == std_v2.size());
  EXPECT_TRUE(s21_v1.capacity() == std_v1.capacity());
  EXPECT_TRUE(s21_v2.capacity() == std_v2.capacity());

  for (s21_vector::size_type count{}; count < s21_v1.size(); count++) {
    EXPECT_TRUE(s21_v1[count] == std_v1[count]);
  }

  for (s21_vector::size_type count{}; count < s21_v2.size(); count++) {
    EXPECT_TRUE(s21_v2[count] == std_v2[count]);
  }
}

TEST(vector2_test, swap02) {
  s21_vector s21_v1{11, 22, 33, 44, 55};
  s21_vector s21_v2;
  std_vector std_v1{11, 22, 33, 44, 55};
  std_vector std_v2;

  s21_v1.swap(s21_v2);
  std_v1.swap(std_v2);

  EXPECT_TRUE(s21_v1.size() == std_v1.size());
  EXPECT_TRUE(s21_v2.size() == std_v2.size());
  EXPECT_TRUE(s21_v1.capacity() == std_v1.capacity());
  EXPECT_TRUE(s21_v2.capacity() == std_v2.capacity());

  for (s21_vector::size_type count{}; count < s21_v1.size(); count++) {
    EXPECT_TRUE(s21_v1[count] == std_v1[count]);
  }

  for (s21_vector::size_type count{}; count < s21_v2.size(); count++) {
    EXPECT_TRUE(s21_v2[count] == std_v2[count]);
  }
}

TEST(vector2_test, assign_operator) {
  s21_vector s21_v1{11, 22, 33, 44, 55};
  s21_vector s21_v2 = s21_v1;

  EXPECT_TRUE(s21_v1.size() == s21_v2.size());
  EXPECT_TRUE(s21_v1.capacity() == s21_v2.capacity());

  for (s21_vector::size_type count{}; count < s21_v2.size(); count++) {
    EXPECT_TRUE(s21_v1[count] == s21_v2[count]);
  }
}

TEST(vector_iterator_test, reference_constructor) {
  s21_vector s21_v1{1, 2, 3, 4, 5};
  s21_iterator itr{s21_v1.begin()};
  s21_iterator itr_ref{itr};

  for (int i = 0; i < 5; i++) {
    EXPECT_TRUE(*(itr + i) == *(itr_ref + i));
  }
}

TEST(vector_iterator_test, iterator_assignment) {
  s21_vector s21_v1{1, 2, 3, 4, 5};
  s21_iterator itr{s21_v1.begin()};
  s21_iterator itr_assign = itr;

  for (int i = 0; i < 5; i++) {
    EXPECT_TRUE(*(itr + i) == *(itr_assign + i));
  }
}

TEST(vector_iterator_test, asterisk_operator_01) {
  s21_vector v{1, 2, 3, 4, 5};
  s21_vector::iterator itr{v.begin()};

  int new_value = 11;
  *itr = new_value;

  EXPECT_TRUE(*itr == new_value);
}

TEST(vector_iterator_test, asterisk_operator_02_except) {
  s21_vector::iterator itr;

  EXPECT_THROW(*itr = 5, std::invalid_argument);
}

TEST(vector_iterator_test, asterisk_operator_03) {
  int arr[] = {1, 2, 3, 4, 5};
  s21_vector v{1, 2, 3, 4, 5};
  s21_iterator itr{v.begin()};

  EXPECT_TRUE(*itr == *arr);
}

TEST(vector_iterator_test, asterisk_operator_04_except) {
  s21_iterator itr;

  EXPECT_THROW(*itr, std::invalid_argument);
}

TEST(vector_iterator_test, prefix_increment) {
  int arr[] = {1, 2, 3, 4, 5};
  s21_vector v{1, 2, 3, 4, 5};
  s21_iterator itr{v.begin()};
  int check = *(++itr);

  EXPECT_TRUE(check == *(arr + 1));
}

TEST(vector_iterator_test, postfix_increment) {
  int arr[] = {1, 2, 3, 4, 5};
  s21_vector v{1, 2, 3, 4, 5};
  s21_iterator itr{v.begin()};
  int check = *(itr++);

  EXPECT_TRUE(check == *arr);
}

TEST(vector_iterator_test, prefix_decrement) {
  int arr[] = {1, 2, 3, 4, 5};
  s21_vector v{1, 2, 3, 4, 5};
  s21_iterator itr{v.begin() + 1};
  int check = *(--itr);

  EXPECT_TRUE(check == *arr);
}

TEST(vector_iterator_test, postfix_decrement) {
  int arr[] = {1, 2, 3, 4, 5};
  s21_vector v{1, 2, 3, 4, 5};
  s21_iterator itr{v.begin() + 1};
  int check = *(itr--);

  EXPECT_TRUE(check == *(arr + 1));
}

TEST(vector_iterator_test, shift_iterator_01) {
  int arr[] = {1, 2, 3, 4, 5};
  s21_vector v{1, 2, 3, 4, 5};
  s21_iterator itr{v.begin()};

  EXPECT_TRUE(*(itr + 1) == *(arr + 1));
}

TEST(vector_iterator_test, shift_iterator_02) {
  int arr[] = {1, 2, 3, 4, 5};
  s21_vector v{1, 2, 3, 4, 5};
  s21_iterator itr{v.begin()};

  itr += 1;

  EXPECT_TRUE(*itr == *(arr + 1));
}

TEST(vector_iterator_test, shift_iterator_03) {
  int arr[] = {1, 2, 3, 4, 5};
  s21_vector v{1, 2, 3, 4, 5};
  s21_iterator itr{v.begin() + 1};

  EXPECT_TRUE(*(itr - 1) == *arr);
}

TEST(vector_iterator_test, shift_iterator_04) {
  int arr[] = {1, 2, 3, 4, 5};
  s21_vector v{1, 2, 3, 4, 5};
  s21_iterator itr{v.begin() + 1};

  itr -= 1;

  EXPECT_TRUE(*itr == *arr);
}

TEST(vector_iterator_test, difference_iterator) {
  s21_vector v{1, 2, 3, 4, 5};
  s21_iterator begin{v.begin()};
  s21_iterator end{v.begin() + 5};

  EXPECT_TRUE(end - begin == 5);
  EXPECT_TRUE(begin - end == 5);
}

TEST(vector_iterator_test, iterator_equal) {
  s21_vector v{1, 2, 3, 4, 5};
  s21_iterator itr{v.begin() + 1};
  s21_iterator copy{itr};

  EXPECT_TRUE(itr == copy);
}

TEST(vector_iterator_test, iterator_not_equal) {
  s21_vector v{1, 2, 3, 4, 5};
  s21_iterator itr{v.begin() + 1};
  s21_iterator copy{itr};

  EXPECT_FALSE(itr != copy);
}
