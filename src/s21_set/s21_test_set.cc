#include <gtest/gtest.h>
#include "s21_set.h"
TEST(set_constructor, different_values) {
    s21::set<int> _set({7, -1, 100, 42});
    EXPECT_EQ(_set.empty(), 0);
    EXPECT_EQ(_set.contains(42), 1);
    EXPECT_EQ(_set.contains(999), 0);
  }
  
  TEST(set_copy_assignment, basic_copy_assignment) {
    s21::set<int> _set({10, 20, 30});
    s21::set<int> copy;
    copy = _set;
    EXPECT_EQ(copy.size(), 3);
    auto it1 = _set.begin();
    auto it2 = copy.begin();
    while (it1 != _set.end()) {
      EXPECT_EQ(*it1, *it2);
      ++it1;
      ++it2;
    }
  }
  
  TEST(set_iterator, check_begin_and_end_order) {
    s21::set<int> _set({15, 5, 25});
    auto it = _set.begin();
    EXPECT_EQ(*it, 5);
    ++it;
    EXPECT_EQ(*it, 15);
    ++it;
    EXPECT_EQ(*it, 25);
    ++it;
    EXPECT_EQ(it, _set.end());
  }
  
  TEST(set_insert, no_duplicate_insert) {
    s21::set<int> _set({1, 2, 3});
    auto result = _set.insert(2);
    EXPECT_FALSE(result.second);
    EXPECT_EQ(_set.size(), 3);
  }
  
  TEST(set_erase, erase_existing_and_nonexisting) {
    s21::set<int> _set({1, 2, 3});
    auto it = _set.find(2);
    _set.erase(it);
    EXPECT_EQ(_set.contains(2), 0);
    EXPECT_EQ(_set.size(), 2);
  }
  
  TEST(set_merge, with_overlap_and_unique) {
    s21::set<int> set1({1, 2, 3});
    s21::set<int> set2({3, 4, 5});
    set1.merge(set2);
    EXPECT_EQ(set1.size(), 5);
    for (int i = 1; i <= 5; ++i) {
      EXPECT_EQ(set1.contains(i), 1);
    }
  }
  
  TEST(set_clear, removes_all) {
    s21::set<int> _set({10, 20, 30});
    _set.clear();
    EXPECT_EQ(_set.empty(), 1);
    EXPECT_EQ(_set.size(), 0);
  }
  
  TEST(set_find, not_found_case) {
    s21::set<int> _set({1, 2, 3});
    auto it = _set.find(999);
    EXPECT_EQ(it, _set.end());
  }
  
  TEST(set_contains, edge_case) {
    s21::set<int> _set;
    EXPECT_EQ(_set.contains(0), 0);
    _set.insert(0);
    EXPECT_EQ(_set.contains(0), 1);
  }
  
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}