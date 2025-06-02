#include "main_test.h"

TEST(multiset_constructor, with_duplicates) {
  s21::multiset<int> ms({1, 2, 2, 3});
  EXPECT_EQ(ms.size(), 4);
  EXPECT_EQ(ms.count(2), 2);
  EXPECT_TRUE(ms.contains(3));
  EXPECT_FALSE(ms.contains(5));
}

// TEST(multiset_copy_assignment, copies_all_elements) {
//   s21::multiset<int> original({1, 1, 2});
//   s21::multiset<int> copy;
//   copy = original;
//   EXPECT_EQ(copy.size(), 3);
//   EXPECT_EQ(copy.count(1), 2);
//   EXPECT_EQ(copy.count(2), 1);
// }

TEST(multiset_move_constructor, from_other_multiset) {
  s21::multiset<int> original({1, 2, 3});
  s21::multiset<int> moved(std::move(original));
  EXPECT_EQ(moved.size(), 3);
  EXPECT_TRUE(original.empty());
}

// TEST(multiset_move_assignment, from_other_multiset) {
//   s21::multiset<int> original({4, 5, 6});
//   s21::multiset<int> moved;
//   moved = std::move(original);
//   EXPECT_EQ(moved.size(), 3);
//   EXPECT_TRUE(original.empty());
// }

TEST(multiset_insert, allows_duplicates) {
  s21::multiset<int> ms({1, 2});
  ms.insert(2);
  ms.insert(1);
  EXPECT_EQ(ms.count(1), 2);
  EXPECT_EQ(ms.count(2), 2);
  EXPECT_EQ(ms.size(), 4);
}

TEST(multiset_erase, erase_single_instance) {
  s21::multiset<int> ms({1, 2, 2, 3});
  auto it = ms.find(2);
  ms.erase(it);
  EXPECT_EQ(ms.count(2), 1);
  EXPECT_EQ(ms.size(), 3);
}

TEST(multiset_erase, erase_end_iterator_no_crash) {
  s21::multiset<int> ms({1, 2, 3});
  auto it = ms.end();
  ms.erase(it);
  EXPECT_EQ(ms.size(), 3);
}

// TEST(multiset_merge, merges_all_elements) {
//   s21::multiset<int> ms1({1, 2});
//   s21::multiset<int> ms2({2, 3});
//   ms1.merge(ms2);
//   EXPECT_EQ(ms1.size(), 4);
//   EXPECT_EQ(ms1.count(2), 2);
//   EXPECT_EQ(ms1.count(3), 1);
//   EXPECT_TRUE(ms2.empty());
// }

TEST(multiset_clear, clears_all_elements) {
  s21::multiset<int> ms({1, 2, 3});
  ms.clear();
  EXPECT_TRUE(ms.empty());
  EXPECT_EQ(ms.size(), 0);
}

TEST(multiset_find, finds_correct_instance) {
  s21::multiset<int> ms({10, 20, 20});
  auto it = ms.find(20);
  EXPECT_EQ(*it, 20);
  EXPECT_NE(it, ms.end());
}

TEST(multiset_contains, works_on_empty_and_inserted) {
  s21::multiset<int> ms;
  EXPECT_FALSE(ms.contains(5));
  ms.insert(5);
  EXPECT_TRUE(ms.contains(5));
}

TEST(multiset_iterator, iterate_order_with_duplicates) {
  s21::multiset<int> ms({5, 1, 5, 3});
  std::vector<int> expected = {1, 3, 5, 5};
  std::vector<int> actual;
  for (auto it = ms.begin(); it != ms.end(); ++it) {
    actual.push_back(*it);
  }
  EXPECT_EQ(actual, expected);
}

TEST(multiset_iterator, const_iteration) {
  const s21::multiset<int> ms({2, 2, 3});
  int sum = 0;
  for (auto it = ms.cbegin(); it != ms.cend(); ++it) {
    sum += *it;
  }
  EXPECT_EQ(sum, 7);
}
