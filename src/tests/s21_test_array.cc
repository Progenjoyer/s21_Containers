#include "main_test.h"

TEST(Array_Constructor, Default_Empty) {
  s21::array<int, 0> arr;

  EXPECT_EQ(arr.empty(), 1);
}

TEST(Array_Constructor, Default_Not_Empty) {
  s21::array<double, 5> arr;

  EXPECT_EQ(arr.empty(), 0);
}

TEST(Array_Constructor, Initializer_List) {
  s21::array<int, 3> arr = {1, 2, 3};

  EXPECT_EQ(arr.size(), 3);
}

TEST(Array_Constructor, Copy) {
  s21::array<int, 3> arr = {1, 2, 3};
  s21::array<int, 3> copy(arr);

  EXPECT_EQ(copy.size(), 3);
}

TEST(Array_Constructor, Move) {
  s21::array<int, 3> arr = {1, 2, 3};
  s21::array<int, 3> move(std::move(arr));

  EXPECT_EQ(arr.empty(), 1);
  EXPECT_EQ(move.size(), 3);
}

TEST(Array_Constructor, Operator_Eq) {
  s21::array<int, 3> arr = {1, 2, 3};
  s21::array<int, 3> move;
  move = std::move(arr);

  EXPECT_EQ(move.size(), 3);
}

TEST(Array_Element_Access, At) {
  s21::array<int, 3> arr = {1, 2, 3};

  EXPECT_EQ(arr.at(1), 2);
}

TEST(Array_Element_Access, At_Wrong) {
  s21::array<int, 3> arr = {1, 2, 3};

  EXPECT_THROW(arr.at(7), std::out_of_range);
}

TEST(Array_Element_Access, Braces_Operator) {
  s21::array<int, 3> arr = {1, 2, 3};

  EXPECT_EQ(arr[1], 2);
}

TEST(Array_Element_Access, Front) {
  s21::array<int, 3> arr = {1, 2, 3};

  EXPECT_EQ(arr.front(), 1);
}

TEST(Array_Element_Access, Back) {
  s21::array<int, 3> arr = {1, 2, 3};

  EXPECT_EQ(arr.back(), 3);
}

TEST(Array_Element_Access, Data) {
  s21::array<int, 3> arr = {1, 2, 3};
  int* value = arr.data();

  EXPECT_EQ(value[0], 1);
}

TEST(Array_Iterators, Begin) {
  s21::array<int, 3> arr = {1, 2, 3};

  EXPECT_EQ(*(arr.begin()), 1);
}

TEST(Array_Iterators, End) {
  s21::array<int, 3> arr = {1, 2, 3};

  EXPECT_EQ(arr.end(), arr.begin() + 3);
}

TEST(Array_Capacity, Empty) {
  s21::array<int, 3> arr = {1, 2, 3};

  EXPECT_EQ(arr.empty(), 0);
}

TEST(Array_Capacity, Size) {
  s21::array<int, 3> arr = {1, 2, 3};

  EXPECT_EQ(arr.size(), 3);
}

TEST(Array_Capacity, Max_Size) {
  s21::array<int, 3> arr = {1, 2, 3};

  EXPECT_EQ(arr.max_size(), 3);
}

TEST(Array_Modifiers, Swap) {
  s21::array<int, 3> arr1 = {1, 2, 3};
  s21::array<int, 3> arr2 = {4, 5, 6};
  arr1.swap(arr2);

  EXPECT_EQ(arr1.front(), 4);
  EXPECT_EQ(arr1.back(), 6);
  EXPECT_EQ(arr2.front(), 1);
  EXPECT_EQ(arr2.back(), 3);
}

TEST(Array_Modifiers, Fill) {
  s21::array<int, 3> arr = {1, 2, 3};
  arr.fill(5);

  EXPECT_EQ(arr.front(), 5);
  EXPECT_EQ(arr.back(), 5);
}