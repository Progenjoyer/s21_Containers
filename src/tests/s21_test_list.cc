#include <list>

#include "main_test.h"

// Function for comparing lists------------------------------------------------
template <typename T>
bool compare_lists(const std::list<T> &std_list, const s21::list<T> &s21_list) {
  bool res = true;
  auto std_iter = std_list.cbegin();
  auto s21_iter = s21_list.cbegin();
  if (std_list.size() != s21_list.size()) {
    res = false;
  }
  for (; std_iter != std_list.cend() && s21_iter != s21_list.cend();
       ++std_iter, ++s21_iter) {
    if (*std_iter != *s21_iter) {
      res = false;
    }
  }
  return res;
}
//----------------------------------------------------------------------------

TEST(ListConstructor, DefaultConstructor) {
  s21::list<char> list_char;
  s21::list<float> list_float;

  EXPECT_TRUE(list_char.empty());
  EXPECT_TRUE(list_float.empty());
}

TEST(ListConstructor, SizeConstructor) {
  s21::list<char> list_char(4);
  s21::list<float> list_float(7);

  EXPECT_FALSE(list_char.empty());
  EXPECT_FALSE(list_float.empty());
}

TEST(ListConstructor, InitListConstructor) {
  s21::list<char> list_char = {'a', 'b', 'c'};
  s21::list<float> list_float = {1.1f, 2.2f, 3.3f};

  EXPECT_FALSE(list_char.empty());
  EXPECT_FALSE(list_float.empty());
}

TEST(ListConstructor, CopyConstructor) {
  s21::list<float> list_float = {1.5f, 2.5f, 3.5f};
  s21::list<float> list_copy(list_float);

  EXPECT_FALSE(list_copy.empty());
  EXPECT_EQ(list_copy.size(), 3);
}

TEST(ListConstructor, MoveConstructor) {
  s21::list<float> list_float = {9.1f, 8.2f, 7.3f};
  s21::list<float> list_moved(std::move(list_float));

  EXPECT_TRUE(list_float.empty());
  EXPECT_FALSE(list_moved.empty());
  EXPECT_EQ(list_moved.size(), 3);
}

TEST(ListConstructor, MoveAssignment) {
  s21::list<char> list_char = {'x', 'y', 'z'};
  s21::list<char> list_assigned;
  list_assigned = std::move(list_char);

  EXPECT_FALSE(list_assigned.empty());
  EXPECT_EQ(list_assigned.size(), 3);
}

TEST(ListElementAccess, FrontAccess) {
  s21::list<char> list_char = {'x', 'y', 'z'};

  EXPECT_EQ(list_char.front(), 'x');
}

TEST(ListElementAccess, FrontThrowOnEmpty) {
  s21::list<char> list_char;

  EXPECT_THROW(list_char.front(), std::out_of_range);
}

TEST(ListElementAccess, BackAccess) {
  s21::list<float> list_float = {0.5f, 1.5f, 2.5f};

  EXPECT_EQ(list_float.back(), 2.5f);
}

TEST(ListElementAccess, BackThrowOnEmpty) {
  s21::list<float> list_float;

  EXPECT_THROW(list_float.back(), std::out_of_range);
}

TEST(ListIterators, BeginIterator) {
  s21::list<char> list_char = {'h', 'e', 'l', 'l', 'o'};

  EXPECT_EQ(*list_char.begin(), 'h');
}

TEST(ListIterators, ConstBeginIterator) {
  const s21::list<int> list_int = {100, 200, 300};

  EXPECT_EQ(*list_int.cbegin(), 100);
}

TEST(ListCapacity, CheckEmpty) {
  s21::list<int> list_nonempty = {42};
  s21::list<int> list_empty;

  EXPECT_FALSE(list_nonempty.empty());
  EXPECT_TRUE(list_empty.empty());
}

TEST(ListCapacity, CheckSize) {
  s21::list<char> list_char = {'a', 'b', 'c', 'd'};

  EXPECT_EQ(list_char.size(), 4);
}

TEST(ListCapacity, CheckMaxSize) {
  s21::list<float> list_float = {1.0f};

  EXPECT_GT(list_float.max_size(), list_float.size());
}

TEST(ListModifiers, ClearList) {
  s21::list<int> list_int = {10, 20, 30};

  list_int.clear();

  EXPECT_TRUE(list_int.empty());
}

TEST(ListModifiers, InsertAtBeginning) {
  s21::list<int> list_int = {20, 30};

  list_int.insert(list_int.begin(), 10);

  EXPECT_EQ(list_int.front(), 10);
}

TEST(ListModifiers, InsertAtEnd) {
  s21::list<int> list_int = {10, 20};

  list_int.insert(list_int.end(), 30);

  EXPECT_EQ(list_int.back(), 30);
}

TEST(ListModifiers, EraseElement) {
  s21::list<int> list_int = {10, 20, 30};

  list_int.erase(list_int.begin());

  EXPECT_EQ(list_int.front(), 20);
}

TEST(ListModifiers, PushAndPopBack) {
  s21::list<int> list_int;

  list_int.push_back(50);
  EXPECT_EQ(list_int.back(), 50);

  list_int.pop_back();
  EXPECT_TRUE(list_int.empty());
}

TEST(ListModifiers, PushAndPopFront) {
  s21::list<int> list_int;

  list_int.push_front(100);
  EXPECT_EQ(list_int.front(), 100);

  list_int.pop_front();
  EXPECT_TRUE(list_int.empty());
}

TEST(ListModifiers, SwapLists) {
  s21::list<int> list_one = {1, 2};
  s21::list<int> list_two = {9, 8, 7};

  list_one.swap(list_two);

  EXPECT_EQ(list_one.size(), 3);
  EXPECT_EQ(list_two.size(), 2);
  EXPECT_EQ(list_one.front(), 9);
}

TEST(ListModifiers, MergeLists) {
  s21::list<int> list_one = {3, 1, 2};
  s21::list<int> list_two = {6, 5, 4};

  list_one.merge(list_two);

  EXPECT_TRUE(list_two.empty());
  EXPECT_EQ(list_one.size(), 6);
}

TEST(ListModifiers, ReverseList) {
  s21::list<int> list_int = {1, 2, 3};

  list_int.reverse();

  EXPECT_EQ(list_int.front(), 3);
  EXPECT_EQ(list_int.back(), 1);
}

TEST(ListModifiers, UniqueElements) {
  s21::list<int> list_int = {1, 1, 2, 2, 3, 3};

  list_int.unique();

  EXPECT_EQ(list_int.size(), 3);
}

TEST(ListModifiers, SortList) {
  s21::list<int> list_int = {5, 3, 4, 1, 2};

  list_int.sort();

  EXPECT_EQ(list_int.front(), 1);
  EXPECT_EQ(list_int.back(), 5);
}

TEST(ListIterators, IteratorIncrement) {
  s21::list<int> list = {10, 20, 30, 40};
  auto it = list.begin();

  EXPECT_EQ(*it, 10);

  ++it;
  EXPECT_EQ(*it, 20);

  ++it;
  EXPECT_EQ(*it, 30);

  ++it;
  EXPECT_EQ(*it, 40);

  ++it;
  EXPECT_EQ(it, list.end());
}

TEST(insert_many, list_1) {
  std::list<int> std_list{1, 2, 3, 4};
  std_list.emplace(std_list.begin(), 2);

  s21::list<int> s21_list{1, 2, 3, 4};
  s21_list.insert_many(s21_list.begin(), 2);

  EXPECT_TRUE(compare_lists(std_list, s21_list));
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(insert_many, list_2) {
  std::list<int> std_list{1, 2, 3, 4};
  std_list.emplace(std_list.end(), 2);

  s21::list<int> s21_list{1, 2, 3, 4};
  s21_list.insert_many(s21_list.end(), 2);

  EXPECT_TRUE(compare_lists(std_list, s21_list));
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(insert_many, list_3) {
  std::list<int> std_list{1, 2, 3, 4};
  auto std_iter = std_list.begin();
  ++std_iter;
  ++std_iter;
  std_list.emplace(std_iter, 10);

  s21::list<int> s21_list{1, 2, 3, 4};
  auto s21_iter = s21_list.begin();
  ++s21_iter;
  ++s21_iter;
  s21_list.insert_many(s21_iter, 10);

  EXPECT_TRUE(compare_lists(std_list, s21_list));
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(insert_many, list_4) {
  std::list<int> std_list;
  std_list.emplace(std_list.begin(), 10);

  s21::list<int> s21_list;
  s21_list.insert_many(s21_list.begin(), 10);

  EXPECT_TRUE(compare_lists(std_list, s21_list));
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(insert_many_front, list_1) {
  std::list<int> std_list;
  std_list.emplace_front(10);

  s21::list<int> s21_list;
  s21_list.insert_many_front(10);

  EXPECT_TRUE(compare_lists(std_list, s21_list));
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(insert_many_front, list_2) {
  std::list<int> std_list{1, 10, 20, 312, 12, 3};
  std_list.emplace_front(10);

  s21::list<int> s21_list{1, 10, 20, 312, 12, 3};
  s21_list.insert_many_front(10);

  EXPECT_TRUE(compare_lists(std_list, s21_list));
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(insert_many_back, list_1) {
  std::list<int> std_list;
  std_list.emplace_back(10);

  s21::list<int> s21_list;
  s21_list.insert_many_back(10);

  EXPECT_TRUE(compare_lists(std_list, s21_list));
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(insert_many_back, list_2) {
  std::list<int> std_list{1, 10, 20, 312, 12, 3};
  std_list.emplace_back(10);

  s21::list<int> s21_list{1, 10, 20, 312, 12, 3};
  s21_list.insert_many_back(10);

  EXPECT_TRUE(compare_lists(std_list, s21_list));
  EXPECT_EQ(std_list.size(), s21_list.size());
}