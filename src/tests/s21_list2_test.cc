#include <list>

#include "../s21_containers.h"
#include "main_test.h"

template <typename T>
static void print_list(const std::list<T> &l);

template <typename T>
static void print_2_lists(const std::list<T> &std_list,
                          const s21::list2<T> &s21_list);

template <typename T>
static bool lists_cmp(const std::list<T> &std_list,
                      const s21::list2<T> &s21_list, bool expect);

TEST(list_test, constructor1) {
  s21::list2<int> list;

  EXPECT_EQ(list.size(), 0);
  EXPECT_EQ(list.cbegin(), list.cend());
  EXPECT_TRUE(list.empty());
}

TEST(list_test, constructor2) {
  size_t n = 5;
  s21::list2<int> list(n);
  auto iter = list.cbegin();

  EXPECT_EQ(list.size(), n);
  for (size_t i = 0; i < n; ++i) {
    EXPECT_EQ(*iter, 0);
  }

  EXPECT_FALSE(list.empty());
}

TEST(list_test, constructor3) {
  s21::list2<int> list_1{1, 2, 3, 4, 5};
  s21::list2<int> list_2{list_1};

  EXPECT_TRUE(list_2 == list_1);
}

TEST(list_test, constructor4) {
  s21::list2<int> list_1{1, 2, 3, 4, 5};
  s21::list2<int> tmp{1, 2, 3, 4, 5};
  s21::list2<int> list_2{std::move(list_1)};

  EXPECT_TRUE(list_1.empty());
  EXPECT_TRUE(list_2 == tmp);
}

TEST(list_test, front) {
  s21::list2<int> list{1, 2, 3, 4, 5};
  EXPECT_EQ(list.front(), 1);
}

TEST(list_test, back) {
  s21::list2<int> list{1, 2, 3, 4, 5};
  EXPECT_EQ(list.back(), 5);
}

TEST(list_test, maxsize) {
  s21::list2<int> list;
  EXPECT_EQ(list.max_size(),
            std::numeric_limits<s21::list2<int>::size_type>::max());
}

TEST(list_test, insert1) {
  s21::list2<int> list;
  auto iter = list.insert(list.begin(), 10);

  EXPECT_EQ(*iter, 10);
}

TEST(list_test, insert2) {
  s21::list2<int> list{10};
  auto iter = list.insert(list.begin(), 20);

  EXPECT_EQ(*iter, 20);
}

TEST(list_test, insert3) {
  s21::list2<int> list_1{1, 2, 3};
  s21::list2<int> list_2{1, 4, 2, 3};

  auto iter_1 = list_1.begin();
  ++iter_1;
  auto iter_2 = list_1.insert(iter_1, 4);

  EXPECT_TRUE(list_1 == list_2);
  EXPECT_EQ(*iter_2, 4);
}

TEST(list_test, erase1) {
  s21::list2<int> s21_list{1};
  s21::list2<int> s21_list_2;
  auto iter = s21_list.begin();

  s21_list.erase(iter);

  EXPECT_TRUE(s21_list == s21_list_2);
}

TEST(list_test, erase2) {
  s21::list2<int> s21_list{1, 2};
  s21::list2<int> s21_list_2{2};
  auto iter = s21_list.begin();

  s21_list.erase(iter);

  EXPECT_TRUE(s21_list == s21_list_2);
}

TEST(list_test, erase3) {
  s21::list2<int> s21_list{1, 2};
  s21::list2<int> s21_list_2{1};
  auto iter = s21_list.begin();
  ++iter;

  s21_list.erase(iter);

  EXPECT_TRUE(s21_list == s21_list_2);
}

TEST(list_test, erase4) {
  s21::list2<int> s21_list{1, 2, 4, 3, 4, 5, 6};
  s21::list2<int> s21_list_2{1, 2, 3, 4, 5, 6};
  auto iter = s21_list.begin();
  ++iter;
  ++iter;

  s21_list.erase(iter);

  EXPECT_TRUE(s21_list == s21_list_2);
}

TEST(list_test, push_back) {
  s21::list2<int> list{1};
  s21::list2<int> list_expected{1, 2};

  list.push_back(2);

  EXPECT_TRUE(list == list_expected);
}

TEST(list_test, push_front) {
  s21::list2<int> list{1, 2};
  s21::list2<int> list_expected{0, 1, 2};

  list.push_front(0);

  EXPECT_TRUE(list == list_expected);
}

TEST(list_test, pop_front_1) {
  std::list<int> std_list{1, 2};
  s21::list2<int> s21_list{1, 2};

  std_list.pop_front();
  s21_list.pop_front();

  EXPECT_TRUE(lists_cmp(std_list, s21_list, true));
}

TEST(list_test, pop_front_2) {
  std::list<int> std_list{1, 2, 3};
  s21::list2<int> s21_list{1, 2, 3};

  std_list.pop_front();
  s21_list.pop_front();

  EXPECT_TRUE(lists_cmp(std_list, s21_list, true));
}

TEST(list_test, pop_front_3) {
  std::list<int> std_list{1};
  s21::list2<int> s21_list{1};

  std_list.pop_front();
  s21_list.pop_front();

  EXPECT_TRUE(lists_cmp(std_list, s21_list, true));
}

TEST(list_test, pop_front_4) {
  std::list<int> std_list{1, 2, 3};
  s21::list2<int> s21_list{1, 2};

  std_list.pop_front();
  s21_list.pop_front();

  EXPECT_FALSE(lists_cmp(std_list, s21_list, false));
}

TEST(list_test, swap_1) {
  std::list<int> std_list_1{1, 2, 3};
  s21::list2<int> s21_list_1{1, 2, 3};

  std::list<int> std_list_2{3, 2, 1};
  s21::list2<int> s21_list_2{3, 2, 1};

  std_list_1.swap(std_list_2);
  s21_list_1.swap(s21_list_2);

  std::list<int> expected_std_list_1{3, 2, 1};
  std::list<int> expected_std_list_2{1, 2, 3};
  s21::list2<int> expected_s21_list_1{3, 2, 1};
  s21::list2<int> expected_s21_list_2{1, 2, 3};

  EXPECT_EQ(std_list_1, expected_std_list_1);
  EXPECT_EQ(std_list_2, expected_std_list_2);

  EXPECT_EQ(s21_list_1, expected_s21_list_1);
  EXPECT_EQ(s21_list_2, expected_s21_list_2);

  EXPECT_TRUE(lists_cmp(std_list_1, s21_list_1, true));
  EXPECT_TRUE(lists_cmp(std_list_2, s21_list_2, true));
}

TEST(list_test, swap_2) {
  std::list<int> std_list_1{1, 2, 3, 5, 6};
  s21::list2<int> s21_list_1{1, 2, 3, 5, 6};

  std::list<int> std_list_2{3, 2, 1};
  s21::list2<int> s21_list_2{3, 2, 1};

  std_list_1.swap(std_list_2);
  s21_list_1.swap(s21_list_2);

  std::list<int> expected_std_list_1{3, 2, 1};
  std::list<int> expected_std_list_2{1, 2, 3, 5, 6};
  s21::list2<int> expected_s21_list_1{3, 2, 1};
  s21::list2<int> expected_s21_list_2{1, 2, 3, 5, 6};

  EXPECT_EQ(std_list_1, expected_std_list_1);
  EXPECT_EQ(std_list_2, expected_std_list_2);

  EXPECT_EQ(s21_list_1, expected_s21_list_1);
  EXPECT_EQ(s21_list_2, expected_s21_list_2);

  EXPECT_TRUE(lists_cmp(std_list_1, s21_list_1, true));
  EXPECT_TRUE(lists_cmp(std_list_2, s21_list_2, true));
}

TEST(list_test, merge_1) {
  s21::list2<int> list_1{1, 3, 5, 7};
  s21::list2<int> list_2{4, 6, 9, 10};
  s21::list2<int> expected_list{1, 3, 4, 5, 6, 7, 9, 10};

  list_1.merge(list_2);

  EXPECT_TRUE(list_1 == expected_list);
  EXPECT_TRUE(list_2.empty());
}

TEST(list_test, merge_2) {
  s21::list2<int> list_1;
  s21::list2<int> list_2{4, 6, 9, 10};
  s21::list2<int> expected_list{4, 6, 9, 10};

  list_1.merge(list_2);

  EXPECT_TRUE(list_1 == expected_list);
  EXPECT_TRUE(list_2.empty());
}

TEST(list_test, merge_3) {
  s21::list2<int> list_1{4, 6, 9, 10};
  s21::list2<int> list_2;
  s21::list2<int> expected_list{4, 6, 9, 10};

  list_1.merge(list_2);

  EXPECT_TRUE(list_1 == expected_list);
  EXPECT_TRUE(list_2.empty());
}

TEST(list_test, merge_4) {
  s21::list2<int> list_1{2, 1, 3, 5, 2, 9, 7};
  s21::list2<int> list_2{1, 4, 5, 3, 4};
  s21::list2<int> expected_list{1, 2, 1, 3, 4, 5, 2, 5, 3, 4, 9, 7};

  list_1.merge(list_2);

  EXPECT_TRUE(list_1 == expected_list);
  EXPECT_TRUE(list_2.empty());
}

TEST(list_test, splice_1) {
  s21::list2<int> s21_list_1{1, 2, 3, 4, 5};
  s21::list2<int> s21_list_2{6, 7, 8, 9};

  s21::list2<int> s21_list_expected{1, 6, 7, 8, 9, 2, 3, 4, 5};

  auto it = s21_list_1.cbegin();
  ++it;

  s21_list_1.splice(it, s21_list_2);

  EXPECT_TRUE(s21_list_1 == s21_list_expected);
}

TEST(list_test, splice_2) {
  s21::list2<int> s21_list_1{1, 2, 3, 4, 5};
  s21::list2<int> s21_list_2{6};

  s21::list2<int> s21_list_expected{6, 1, 2, 3, 4, 5};

  auto it = s21_list_1.cbegin();

  s21_list_1.splice(it, s21_list_2);

  EXPECT_TRUE(s21_list_1 == s21_list_expected);
}

TEST(list_test, splice_3) {
  s21::list2<int> s21_list_1;
  s21::list2<int> s21_list_2{6};

  s21::list2<int> s21_list_expected{6};

  s21::list2<int>::const_iterator iter = s21_list_1.cbegin();

  s21_list_1.splice(iter, s21_list_2);

  EXPECT_TRUE(s21_list_1 == s21_list_expected);
}

TEST(list_test, splice_4) {
  s21::list2<int> s21_list_1{1, 2, 3, 4, 5};
  s21::list2<int> s21_list_2;

  s21::list2<int> s21_list_expected{1, 2, 3, 4, 5};
  std::list<int> std_expected{1, 2, 3, 4, 5};

  auto s21_iter = s21_list_1.cbegin();

  s21_list_1.splice(s21_iter, s21_list_2);

  EXPECT_TRUE(s21_list_1 == s21_list_expected);
}

TEST(list_test, reverse_1) {
  s21::list2<int> list{2, 1, 3, 5, 2, 9, 7};
  s21::list2<int> list_expected{7, 9, 2, 5, 3, 1, 2};

  list.reverse();

  EXPECT_TRUE(list == list_expected);
}

TEST(list_test, reverse_2) {
  s21::list2<int> list{2, 1};
  s21::list2<int> list_expected{1, 2};

  list.reverse();

  EXPECT_TRUE(list == list_expected);
}

TEST(list_test, reverse_3) {
  s21::list2<int> list{1};
  s21::list2<int> list_expected{1};

  list.reverse();

  EXPECT_TRUE(list == list_expected);
}

TEST(list_test, unique_1) {
  s21::list2<int> list{2, 2, 1, 2, 2, 2, 3, 3, 4, 1};
  s21::list2<int> list_expected{2, 1, 2, 3, 4, 1};

  list.unique();

  EXPECT_TRUE(list == list_expected);
}

TEST(list_test, sort_1) {
  s21::list2<int> list{1};
  s21::list2<int> list_expected{1};
  list.sort();

  EXPECT_TRUE(list == list_expected);
}

TEST(list_test, sort_2) {
  s21::list2<int> list{3, 2, 1};
  s21::list2<int> list_expected{1, 2, 3};
  list.sort();

  EXPECT_TRUE(list == list_expected);
}

TEST(list_test, sort_3) {
  s21::list2<int> list{2, 3, 2};
  s21::list2<int> list_expected{2, 2, 3};
  list.sort();

  EXPECT_TRUE(list == list_expected);
}

TEST(list_test, sort_4) {
  s21::list2<int> list{9, 1, 3, 2, 1, 3, 4, 9, 8, 2, 3, -19, 0};
  s21::list2<int> list_expected{-19, 0, 1, 1, 2, 2, 3, 3, 3, 4, 8, 9, 9};
  list.sort();

  EXPECT_TRUE(list == list_expected);
}

TEST(list_test, sort_5) {
  s21::list2<int> list{3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9,
                       7, 9, 3, 2, 3, 8, 4, 6, 2, 6, 4, 3};
  s21::list2<int> list_expected{1, 1, 2, 2, 2, 3, 3, 3, 3, 3, 4, 4, 4,
                                5, 5, 5, 6, 6, 6, 7, 8, 8, 9, 9, 9};
  list.sort();

  EXPECT_TRUE(list == list_expected);
}

TEST(list_test, sort_6) {
  s21::list2<int> list{20, -1, 15, 2,  2,  8,  4, 4, 7,  6,  5, 5,
                       0,  -3, 10, 12, 11, -2, 9, 3, 13, 14, 1, -5};
  s21::list2<int> list_expected{-5, -3, -2, -1, 0, 1,  2,  2,  3,  4,  4,  5,
                                5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15, 20};
  list.sort();

  EXPECT_TRUE(list == list_expected);
}

TEST(list_test, insert_many_1) {
  std::list<int> std_list{1, 2, 3, 4};
  std_list.emplace(std_list.begin(), 2);

  s21::list2<int> s21_list{1, 2, 3, 4};
  s21_list.insert_many(s21_list.begin(), 2);

  EXPECT_TRUE(lists_cmp(std_list, s21_list, true));
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(list_test, insert_many_2) {
  std::list<int> std_list{1, 2, 3, 4};
  std_list.emplace(std_list.end(), 2);

  s21::list2<int> s21_list{1, 2, 3, 4};
  s21_list.insert_many(s21_list.end(), 2);

  EXPECT_TRUE(lists_cmp(std_list, s21_list, true));
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(list_test, insert_many_3) {
  std::list<int> std_list{1, 2, 3, 4};
  auto std_iter = std_list.begin();
  std_iter++;
  std_iter++;
  std_list.emplace(std_iter, 10);

  s21::list2<int> s21_list{1, 2, 3, 4};
  auto s21_iter = s21_list.begin();
  s21_iter++;
  s21_iter++;
  s21_list.insert_many(s21_iter, 10);

  EXPECT_TRUE(lists_cmp(std_list, s21_list, true));
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(list_test, insert_many_4) {
  std::list<int> std_list;
  std_list.emplace(std_list.begin(), 10);

  s21::list2<int> s21_list;
  s21_list.insert_many(s21_list.begin(), 10);

  EXPECT_TRUE(lists_cmp(std_list, s21_list, true));
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(list_test, insert_many_front_1) {
  std::list<int> std_list;
  std_list.emplace_front(10);

  s21::list2<int> s21_list;
  s21_list.insert_many_front(10);

  EXPECT_TRUE(lists_cmp(std_list, s21_list, true));
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(list_test, insert_many_front_2) {
  std::list<int> std_list{1, 10, 20, 312, 12, 3};
  std_list.emplace_front(10);

  s21::list2<int> s21_list{1, 10, 20, 312, 12, 3};
  s21_list.insert_many_front(10);

  EXPECT_TRUE(lists_cmp(std_list, s21_list, true));
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(list_test, insert_many_back_1) {
  std::list<int> std_list;
  std_list.emplace_back(10);

  s21::list2<int> s21_list;
  s21_list.insert_many_back(10);

  EXPECT_TRUE(lists_cmp(std_list, s21_list, true));
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(list_test, insert_many_back_2) {
  std::list<int> std_list{1, 10, 20, 312, 12, 3};
  std_list.emplace_back(10);

  s21::list2<int> s21_list{1, 10, 20, 312, 12, 3};
  s21_list.insert_many_back(10);

  EXPECT_TRUE(lists_cmp(std_list, s21_list, true));
  EXPECT_EQ(std_list.size(), s21_list.size());
}

// additionally function definitions - - - - - - - - - - - - - - - - - - -
template <typename T>
static void print_list(const std::list<T> &l) {
  for (auto it = l.cbegin(); it != l.cend(); ++it) {
    std::cout << *it << " ";
  }
  std::cout << std::endl;
}

template <typename T>
static void print_2_lists(const std::list<T> &std_list,
                          const s21::list2<T> &s21_list) {
  std::cout << "std_list(size = " << std_list.size() << "):" << std::endl;

  print_list(std_list);

  std::cout << "s21_list(size = " << s21_list.size() << "):" << std::endl;

  s21_list.print();
}

template <typename T>
static bool lists_cmp(const std::list<T> &std_list,
                      const s21::list2<T> &s21_list, bool expect) {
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

  if (res != expect) {
    print_2_lists(std_list, s21_list);
  }
  return res;
}