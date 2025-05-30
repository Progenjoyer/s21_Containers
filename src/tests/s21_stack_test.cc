#include <list>
#include <stack>

#include "../s21_containers.h"
#include "./main_test.h"

template <typename T>
static bool stackscmp(std::stack<T, std::list<int>> &std_stack,
                      s21::stack<T, s21::list2<int>> &s21_stack);

template <typename T>
static bool stackscmp(std::stack<T> &std_stack, s21::stack<T> &s21_stack);

TEST(stack_test, constructor1) {
  s21::stack<int> s;

  EXPECT_TRUE(s.empty());
}

TEST(stack_test, constructor2) {
  s21::list2<int> s21_list{1, 2, 3};
  std::list<int> std_list{1, 2, 3};

  s21::stack<int, s21::list2<int>> s21_stack(s21_list);
  std::stack<int, std::list<int>> std_stack(std_list);
  EXPECT_EQ(s21_stack.size(), std_stack.size());

  EXPECT_TRUE(stackscmp(std_stack, s21_stack));
}

TEST(stack_test, constructor3) {
  s21::list2<int> s21_list{3, 4, 1, 2, 9};
  std::list<int> std_list{3, 4, 1, 2, 9};

  s21::stack<int, s21::list2<int>> s21_stack(s21_list);
  std::stack<int, std::list<int>> std_stack(std_list);

  EXPECT_EQ(s21_stack.size(), std_stack.size());

  EXPECT_TRUE(stackscmp(std_stack, s21_stack));
}

TEST(stack_test, constructor4) {
  s21::list2<int> s21_list{1, 2, 3, 4};
  std::list<int> std_list{1, 2, 3};

  s21::stack<int, s21::list2<int>> s21_stack(s21_list);
  std::stack<int, std::list<int>> std_stack(std_list);

  EXPECT_FALSE(stackscmp(std_stack, s21_stack));
}

TEST(stack_test, constructor5) {
  s21::list2<int> s21_list{1, 2, 3};
  std::list<int> std_list{1, 2, 3};

  s21::stack<int, s21::list2<int>> s21_stack(std::move(s21_list));
  std::stack<int, std::list<int>> std_stack(std::move(std_list));
  EXPECT_EQ(s21_stack.size(), std_stack.size());

  EXPECT_TRUE(s21_list.empty());
  EXPECT_TRUE(std_list.empty());
  EXPECT_TRUE(stackscmp(std_stack, s21_stack));
}

TEST(stack_test, constructor6) {
  s21::list2<int> s21_list{3, 4, 1, 2, 9};
  std::list<int> std_list{3, 4, 1, 2, 9};

  s21::stack<int, s21::list2<int>> s21_stack(std::move(s21_list));
  std::stack<int, std::list<int>> std_stack(std::move(std_list));

  EXPECT_EQ(s21_stack.size(), std_stack.size());

  EXPECT_TRUE(s21_list.empty());
  EXPECT_TRUE(std_list.empty());

  EXPECT_TRUE(stackscmp(std_stack, s21_stack));
}

TEST(stack_test, constructor7) {
  s21::stack<int> s21_original;
  std::stack<int> std_original;

  s21_original.push(1);
  s21_original.push(2);
  s21_original.push(3);

  std_original.push(1);
  std_original.push(2);
  std_original.push(3);

  s21::stack<int> s21_copy(s21_original);
  std::stack<int> std_copy(std_original);

  EXPECT_EQ(s21_original.size(), std_original.size());
  EXPECT_EQ(std_copy.size(), s21_copy.size());

  EXPECT_TRUE(stackscmp(std_copy, s21_copy));
}

TEST(stack_test, constructor8) {
  s21::stack<int> s21_original;
  std::stack<int> std_original;

  s21_original.push(1);
  s21_original.push(2);
  s21_original.push(3);
  s21_original.push(6);

  std_original.push(1);
  std_original.push(2);
  std_original.push(3);

  s21::stack<int> s21_copy(s21_original);
  std::stack<int> std_copy(std_original);

  EXPECT_NE(s21_original.size(), std_original.size());
  EXPECT_NE(std_copy.size(), s21_copy.size());

  EXPECT_FALSE(stackscmp(std_copy, s21_copy));
}

TEST(stack_test, constructor9) {
  s21::stack<int> s21_original;
  std::stack<int> std_original;

  s21_original.push(1);
  s21_original.push(2);
  s21_original.push(3);

  std_original.push(1);
  std_original.push(2);
  std_original.push(3);

  s21::stack<int> s21_copy(std::move(s21_original));
  std::stack<int> std_copy(std::move(std_original));

  EXPECT_EQ(s21_original.size(), std_original.size());
  EXPECT_EQ(std_copy.size(), s21_copy.size());

  EXPECT_TRUE(stackscmp(std_copy, s21_copy));
}

TEST(stack_test, push) {
  s21::stack<int> s21_original;
  std::stack<int> std_original;

  int num = 1;
  s21_original.push(num);
  s21_original.push(num);
  s21_original.push(num);

  std_original.push(num);
  std_original.push(num);
  std_original.push(num);

  s21::stack<int> s21_copy(std::move(s21_original));
  std::stack<int> std_copy(std::move(std_original));

  EXPECT_EQ(s21_original.size(), std_original.size());
  EXPECT_EQ(std_copy.size(), s21_copy.size());

  EXPECT_TRUE(stackscmp(std_copy, s21_copy));
}

TEST(stack_test, insert_many1) {
  std::stack<int> std_s;
  s21::stack<int> s21_s;

  std_s.emplace(12);
  s21_s.insert_many(12);

  EXPECT_EQ(std_s.size(), s21_s.size());
  EXPECT_TRUE(stackscmp(std_s, s21_s));
}

TEST(stack_test, insert_many2) {
  s21::list2<int> s21_list{3, 4, 1, 2, 9};
  std::list<int> std_list{3, 4, 1, 2, 9};

  s21::stack<int, s21::list2<int>> s21_stack(std::move(s21_list));
  std::stack<int, std::list<int>> std_stack(std::move(std_list));

  std_stack.emplace(12);
  s21_stack.insert_many(12);

  EXPECT_EQ(s21_stack.size(), std_stack.size());

  EXPECT_TRUE(s21_list.empty());
  EXPECT_TRUE(std_list.empty());

  EXPECT_TRUE(stackscmp(std_stack, s21_stack));
}

// additionally functions -----------------------------------------
template <typename T>
static bool stackscmp(std::stack<T, std::list<int>> &std_stack,
                      s21::stack<T, s21::list2<int>> &s21_stack) {
  if (std_stack.size() != s21_stack.size()) {
    return false;
  }

  while (!std_stack.empty() && !s21_stack.empty()) {
    if (std_stack.top() != s21_stack.top()) {
      return false;
    }

    std_stack.pop();
    s21_stack.pop();
  }

  return true;
}

template <typename T>
static bool stackscmp(std::stack<T> &std_stack, s21::stack<T> &s21_stack) {
  if (std_stack.size() != s21_stack.size()) {
    return false;
  }

  while (!std_stack.empty() && !s21_stack.empty()) {
    if (std_stack.top() != s21_stack.top()) {
      return false;
    }

    std_stack.pop();
    s21_stack.pop();
  }

  return true;
}
