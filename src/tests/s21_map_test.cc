#include <map>

#include "./main_test.h"

using s21_map = s21::map<const int, int>;
using std_map = std::map<const int, int>;

void compare(s21_map m1, std_map m2);

TEST(map_test, constructor01) {
  s21_map s21_m;
  std_map std_m;

  compare(s21_m, std_m);
}

TEST(map_test, constructor02_init_list) {
  s21_map s21_m = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};
  std_map std_m = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};

  compare(s21_m, std_m);
}

TEST(map_test, constructor03) {
  s21_map s21_m1 = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};
  s21_map s21_m2 = s21_m1;
  std_map std_m1 = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};
  std_map std_m2 = std_m1;

  compare(s21_m2, std_m2);
}

TEST(map_test, constructor04) {
  s21_map s21_m1 = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};
  s21_map s21_m2 = std::move(s21_m1);
  std_map std_m1 = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};
  std_map std_m2 = std::move(std_m1);

  compare(s21_m2, std_m2);

  EXPECT_TRUE(s21_m1.empty());
  EXPECT_TRUE(std_m1.empty());
}

TEST(map_test, assignment_operator_01) {
  s21_map s21_m1 = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};
  s21_map s21_m2;
  s21_m2 = s21_m1;
  std_map std_m1 = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};
  std_map std_m2;
  std_m2 = std_m1;

  EXPECT_EQ(s21_m2.empty(), std_m2.empty());
  EXPECT_EQ(s21_m2.size(), std_m2.size());

  compare(s21_m2, std_m2);
}

TEST(map_test, assignment_operator_02) {
  s21_map s21_m1 = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};
  s21_map s21_m2;
  s21_m2 = std::move(s21_m1);
  std_map std_m1 = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};
  std_map std_m2;
  std_m2 = std::move(std_m1);

  compare(s21_m2, std_m2);

  EXPECT_TRUE(s21_m1.empty());
  EXPECT_TRUE(std_m1.empty());
}

TEST(map_test, insert) {
  s21_map s21_m;
  std_map std_m;

  auto s21_result = s21_m.insert({1, 1});
  auto std_result = std_m.insert({1, 1});
  compare(s21_m, std_m);

  s21_result = s21_m.insert({2, 2});
  std_result = std_m.insert({2, 2});
  compare(s21_m, std_m);

  s21_result = s21_m.insert({1, 3});
  std_result = std_m.insert({1, 3});
  compare(s21_m, std_m);
}

TEST(map_test, insert_many_and_emplace) {
  s21_map s21_m;
  std_map std_m;

  auto s21_result = s21_m.insert_many(1, 1);
  auto std_result = std_m.emplace(1, 1);
  EXPECT_EQ(s21_result.second, std_result.second);
  EXPECT_EQ((*s21_result.first).first, (*std_result.first).first);
  EXPECT_EQ((*s21_result.first).second, (*std_result.first).second);
  EXPECT_EQ(s21_m.size(), std_m.size());

  s21_result = s21_m.insert_many(1, 2);
  std_result = std_m.emplace(1, 2);
  EXPECT_EQ(s21_result.second, std_result.second);
  EXPECT_EQ(s21_m.size(), std_m.size());

  s21_result = s21_m.insert_many(2, 2);
  std_result = std_m.emplace(2, 2);
  EXPECT_EQ(s21_result.second, std_result.second);
  EXPECT_EQ((*s21_result.first).first, (*std_result.first).first);
  EXPECT_EQ((*s21_result.first).second, (*std_result.first).second);
  EXPECT_EQ(s21_m.size(), std_m.size());

  s21_result = s21_m.insert_many(3, 3);
  std_result = std_m.emplace(3, 3);
  EXPECT_EQ(s21_result.second, std_result.second);
  EXPECT_EQ((*s21_result.first).first, (*std_result.first).first);
  EXPECT_EQ((*s21_result.first).second, (*std_result.first).second);
  EXPECT_EQ(s21_m.size(), std_m.size());

  s21_result = s21_m.insert_many(4, 4);
  std_result = std_m.emplace(4, 4);
  EXPECT_EQ(s21_result.second, std_result.second);
  EXPECT_EQ((*s21_result.first).first, (*std_result.first).first);
  EXPECT_EQ((*s21_result.first).second, (*std_result.first).second);
  EXPECT_EQ(s21_m.size(), std_m.size());

  s21_result = s21_m.insert_many(5, 5);
  std_result = std_m.emplace(5, 5);
  EXPECT_EQ(s21_result.second, std_result.second);
  EXPECT_EQ((*s21_result.first).first, (*std_result.first).first);
  EXPECT_EQ((*s21_result.first).second, (*std_result.first).second);
  EXPECT_EQ(s21_m.size(), std_m.size());
}

TEST(map_test, insert_or_assign) {
  s21_map s21_m;
  std_map std_m;

  auto s21_result = s21_m.insert_or_assign(1, 1);
  auto std_result = std_m.insert_or_assign(1, 1);
  EXPECT_EQ(s21_result.second, std_result.second);
  EXPECT_EQ((*s21_result.first).first, (*std_result.first).first);
  EXPECT_EQ((*s21_result.first).second, (*std_result.first).second);
  EXPECT_EQ(s21_m.size(), std_m.size());

  s21_result = s21_m.insert_or_assign(1, 2);
  std_result = std_m.insert_or_assign(1, 2);
  EXPECT_EQ(s21_result.second, std_result.second);
  EXPECT_EQ((*s21_result.first).first, (*std_result.first).first);
  EXPECT_EQ((*s21_result.first).second, (*std_result.first).second);
  EXPECT_EQ(s21_m.size(), std_m.size());

  compare(s21_m, std_m);
}

TEST(map_test, erase) {
  s21_map s21_m = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};
  std_map std_m = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};

  s21_m.erase(s21_m.begin());
  EXPECT_EQ((*(s21_m.begin())).first, (*(++std_m.begin())).first);

  s21_m.erase(s21_m.begin());
  std_m.erase(std_m.begin());
  std_m.erase(std_m.begin());
  compare(s21_m, std_m);
}

TEST(map_test, clear) {
  s21_map s21_m = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};
  std_map std_m = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};

  s21_m.clear();
  std_m.clear();
  compare(s21_m, std_m);
}

TEST(map_test, contains) {
  s21_map s21_m = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};
  std_map std_m = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};

  compare(s21_m, std_m);
  EXPECT_FALSE(s21_m.contains(6));
}

TEST(map_test, at) {
  s21_map s21_m = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};
  std_map std_m = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};

  compare(s21_m, std_m);
  EXPECT_THROW(s21_m.at(6), std::out_of_range);
  EXPECT_THROW(std_m.at(6), std::out_of_range);
}

TEST(map_test, index_access) {
  s21_map s21_m = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};
  std_map std_m = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};

  compare(s21_m, std_m);
  s21_m[6] = 6;
  std_m[6] = 6;
  compare(s21_m, std_m);
  s21_m[3] = 11;
  std_m[3] = 11;
  compare(s21_m, std_m);
}

TEST(map_test, swap) {
  s21_map s21_m1 = {{1, 1}, {2, 2}, {3, 3}};
  s21_map s21_m2 = {{4, 4}, {5, 5}, {6, 6}};
  std_map std_m1 = {{1, 1}, {2, 2}, {3, 3}};
  std_map std_m2 = {{4, 4}, {5, 5}, {6, 6}};

  s21_m1.swap(s21_m2);
  std_m1.swap(std_m2);
  compare(s21_m1, std_m1);
  compare(s21_m2, std_m2);
}

TEST(map_test, merge01) {
  s21_map s21_m1 = {{1, 1}, {2, 2}, {3, 3}};
  s21_map s21_m2 = {{4, 4}, {5, 5}, {6, 6}};
  std_map std_m1 = {{1, 1}, {2, 2}, {3, 3}};
  std_map std_m2 = {{4, 4}, {5, 5}, {6, 6}};

  s21_m1.merge(s21_m2);
  std_m1.merge(std_m2);

  compare(s21_m1, std_m1);
  compare(s21_m2, std_m2);
}

TEST(map_test, merge02) {
  s21_map s21_m1 = {{1, 1},   {2, 2},   {3, 3},   {10, 10},
                    {20, 20}, {30, 30}, {40, 40}, {50, 50}};
  s21_map s21_m2 = {{4, 4},    {5, 5},    {6, 6},   {10, 100},
                    {20, 200}, {30, 300}, {60, 60}, {70, 70}};

  std_map std_m1 = {{1, 1},   {2, 2},   {3, 3},   {10, 10},
                    {20, 20}, {30, 30}, {40, 40}, {50, 50}};
  std_map std_m2 = {{4, 4},    {5, 5},    {6, 6},   {10, 100},
                    {20, 200}, {30, 300}, {60, 60}, {70, 70}};

  s21_m1.merge(s21_m2);
  std_m1.merge(std_m2);

  compare(s21_m1, std_m1);
  compare(s21_m2, std_m2);
}

void compare(s21_map m1, std_map m2) {
  auto s21_itr = m1.begin();
  auto std_itr = m2.begin();

  if (m1.size()) {
    for (; s21_itr != m1.end(); s21_itr++, std_itr++) {
      EXPECT_EQ((*s21_itr).first, (*std_itr).first);
      EXPECT_EQ((*s21_itr).second, (*std_itr).second);
    }
  }

  EXPECT_EQ(m1.size(), m2.size());
  EXPECT_EQ(m1.empty(), m2.empty());
}