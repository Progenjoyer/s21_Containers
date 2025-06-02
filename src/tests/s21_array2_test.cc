#include <array>

#include "./../s21_containersplus.h"
#include "./main_test.h"

template <typename T, std::size_t N>
static bool compare_arrays(std::array<T, N> std_array,
                           s21::array2<T, N> s21_array2);

TEST(array2_test, constructor01) {
  s21::array2<int, 15> arr_2;

  for (std::size_t i = 0; i < 15; ++i) {
    EXPECT_EQ(arr_2[i], 0);
  }
}

TEST(array2_test, constructor02) {
  std::array<int, 5> std_original{1, 2, 3, 4, 5};
  s21::array2<int, 5> s21_original{1, 2, 3, 4, 5};

  std::array<int, 5> std_copy(std_original);
  s21::array2<int, 5> s21_copy(s21_original);

  EXPECT_TRUE(compare_arrays(std_copy, s21_copy));
}

TEST(array2_test, constructor03) {
  std::array<int, 5> std_original{1, 2, 3, 4, 5};
  s21::array2<int, 5> s21_original{1, 2, 3, 4, 5};

  std::array<int, 5> std_move(std::move(std_original));
  s21::array2<int, 5> s21_move(std::move(s21_original));

  EXPECT_TRUE(compare_arrays(std_move, s21_move));
}

TEST(array2_test, constructor04) {
  std::array<int, 6> std_original{1, 2, 3, 4, 5, 6};
  s21::array2<int, 6> s21_original{1, 2, 3, 4, 5};

  std::array<int, 6> std_move(std::move(std_original));
  s21::array2<int, 6> s21_move(std::move(s21_original));

  EXPECT_FALSE(compare_arrays(std_move, s21_move));
}

TEST(array2_test, assignment_operator_01) {
  s21::array2<int, 5> arr1 = {1, 2, 3, 4, 5};
  s21::array2<int, 5> arr2 = {6, 7, 8, 9, 10};

  arr1 = arr2;

  for (size_t i = 0; i < arr1.size(); ++i) {
    EXPECT_EQ(arr1[i], arr2[i]);
  }
}

TEST(array2_test, assignment_operator_02) {
  s21::array2<int, 5> arr1 = {1, 2, 3, 4, 5};
  s21::array2<int, 5> arr2 = {6, 7, 8, 9, 10};

  arr1 = std::move(arr2);

  for (size_t i = 0; i < arr1.size(); ++i) {
    EXPECT_EQ(arr1[i], static_cast<int>(i) + 6);
  }
}

TEST(array2_test, at01) {
  s21::array2<int, 5> arr{1, 2, 3, 4, 5};

  EXPECT_EQ(arr.at(0), 1);
  EXPECT_EQ(arr.at(1), 2);
  EXPECT_EQ(arr.at(2), 3);
  EXPECT_EQ(arr.at(3), 4);
  EXPECT_EQ(arr.at(4), 5);
  EXPECT_EQ(arr.size(), 5);
}

TEST(array2_test, at02) {
  s21::array2<int, 10> arr{-20, 10, 14, -2, 3, 0, 2, 8};

  EXPECT_EQ(arr.at(0), -20);
  EXPECT_EQ(arr.at(1), 10);
  EXPECT_EQ(arr.at(2), 14);
  EXPECT_EQ(arr.at(3), -2);
  EXPECT_EQ(arr.at(4), 3);
  EXPECT_EQ(arr.at(5), 0);
  EXPECT_EQ(arr.at(6), 2);
  EXPECT_EQ(arr.at(7), 8);
  EXPECT_EQ(arr.at(8), 0);
  EXPECT_EQ(arr.at(9), 0);
}

TEST(array2_test, at03_fail1) {
  s21::array2<int, 5> arr{1, 2, 3, 4, 5};

  EXPECT_EQ(arr.at(0), 1);
  EXPECT_EQ(arr.at(1), 2);
  EXPECT_EQ(arr.at(2), 3);
  EXPECT_EQ(arr.at(3), 4);
  EXPECT_NE(arr.at(4), 6);
}

TEST(array2_test, at04_fail2) {
  s21::array2<int, 5> arr{1, 2, 3, 4, 5};

  EXPECT_THROW(arr.at(5), std::out_of_range);
}

TEST(array2_test, access_index) {
  s21::array2<int, 5> arr{1, 2, 3, 4, 5};

  EXPECT_EQ(arr[0], 1);
  EXPECT_EQ(arr[1], 2);
  EXPECT_EQ(arr[2], 3);
  EXPECT_EQ(arr[3], 4);
  EXPECT_EQ(arr[4], 5);
}

TEST(array2_test, front01) {
  s21::array2<int, 5> arr{19, 2, 3, 4, 5};

  EXPECT_EQ(arr.front(), 19);
}

TEST(array2_test, front02) {
  s21::array2<int, 5> arr{19, 2, 3, 4, 5};

  EXPECT_EQ(arr.front() = 6, 6);
  EXPECT_EQ(arr[0], 6);
}

TEST(array2_test, back01) {
  s21::array2<int, 5> arr{19, 2, 3, 4, 5};

  EXPECT_EQ(arr.back(), 5);
}

TEST(array2_test, back02) {
  s21::array2<int, 5> arr{19, 2, 3, 4, 5};

  EXPECT_EQ(arr.back() = 10, 10);
  EXPECT_EQ(arr[4], 10);
}

TEST(array2_test, data01) {
  s21::array2<int, 5> arr{20, 1, 2, 3};

  EXPECT_EQ(*(arr.data()), 20);
}

TEST(array2_test, data02) {
  s21::array2<int, 5> arr{20, 1, 2, 3};

  EXPECT_EQ(*(arr.data()) = 3, 3);
}

TEST(array2_test, begin01) {
  s21::array2<int, 5> arr{20, 1, 2, 3};

  auto itr = arr.begin();

  EXPECT_EQ(*itr, 20);
  ++itr;
  EXPECT_EQ(*itr, 1);
  ++itr;
  EXPECT_EQ(*itr, 2);
  ++itr;
  EXPECT_EQ(*itr, 3);
}

TEST(array2_test, begin02) {
  s21::array2<int, 5> arr{20, 1, 2, 3};

  auto itr = arr.begin();

  *itr = 5;
  EXPECT_EQ(*itr, 5);
  ++itr;
  *itr = 500;
  EXPECT_EQ(*itr, 500);
  ++itr;
  *itr = 20;
  EXPECT_EQ(*itr, 20);
  ++itr;
  *itr = 10;
  EXPECT_EQ(*itr, 10);
}

TEST(array2_test, end01) {
  s21::array2<int, 5> arr{20, 1, 2, 3};

  auto itr = arr.end();
  --itr;
  EXPECT_EQ(*itr, 0);
  --itr;
  EXPECT_EQ(*itr, 3);
  --itr;
  EXPECT_EQ(*itr, 2);
  --itr;
  EXPECT_EQ(*itr, 1);
  --itr;
  EXPECT_EQ(*itr, 20);
}

TEST(array2_test, end02) {
  s21::array2<int, 5> arr{20, 1, 2, 3};

  auto itr = arr.end();
  --itr;
  *itr = 10;
  EXPECT_EQ(*itr, 10);
  --itr;
  *itr = 20;
  EXPECT_EQ(*itr, 20);
  --itr;
  *itr = 300;
  EXPECT_EQ(*itr, 300);
  --itr;
  *itr = 100;
  EXPECT_EQ(*itr, 100);
  --itr;
  *itr = 213;
  EXPECT_EQ(*itr, 213);
}

TEST(array2_test, cbegin) {
  s21::array2<int, 5> arr{20, 1, 2, 3};

  auto itr = arr.begin();

  EXPECT_EQ(*itr, 20);
  ++itr;
  EXPECT_EQ(*itr, 1);
  ++itr;
  EXPECT_EQ(*itr, 2);
  ++itr;
  EXPECT_EQ(*itr, 3);
}

TEST(array2_test, cend) {
  s21::array2<int, 5> arr{20, 1, 2, 3};

  auto itr = arr.end();
  --itr;
  EXPECT_EQ(*itr, 0);
  --itr;
  EXPECT_EQ(*itr, 3);
  --itr;
  EXPECT_EQ(*itr, 2);
  --itr;
  EXPECT_EQ(*itr, 1);
  --itr;
  EXPECT_EQ(*itr, 20);
}

TEST(array2_test, empty) {
  s21::array2<int, 5> arr{20, 1, 2, 3};

  EXPECT_FALSE(arr.empty());
}

TEST(array2_test, maxsize) {
  std::array<int, 5> arr_1{20, 1, 2, 3};
  s21::array2<int, 5> arr_2{20, 1, 2, 3};

  EXPECT_EQ(arr_1.max_size(), arr_2.max_size());
}

TEST(array2_test, swap) {
  std::array<int, 5> original_1{0, 1, 2, 3, 4};
  s21::array2<int, 5> original_2{0, 1, 2, 3, 4};

  std::array<int, 5> arr_1{4, 3, 2, 1, 0};
  s21::array2<int, 5> arr_2{4, 3, 2, 1, 0};

  arr_1.swap(original_1);
  arr_2.swap(original_2);

  EXPECT_EQ(arr_1[0], 0);
  EXPECT_EQ(arr_1[1], 1);
  EXPECT_EQ(arr_1[2], 2);
  EXPECT_EQ(arr_1[3], 3);
  EXPECT_EQ(arr_1[4], 4);

  EXPECT_EQ(arr_2[4], 4);
  EXPECT_EQ(arr_2[3], 3);
  EXPECT_EQ(arr_2[2], 2);
  EXPECT_EQ(arr_2[1], 1);
  EXPECT_EQ(arr_2[0], 0);
}

template <typename T, std::size_t N>
static bool compare_arrays(std::array<T, N> std_array,
                           s21::array2<T, N> s21_array2) {
  if (std_array.size() != s21_array2.size()) {
    return false;
  }

  for (std::size_t i = 0; i < N; ++i) {
    if (std_array[i] != s21_array2[i]) {
      return false;
    }
  }

  return true;
}
