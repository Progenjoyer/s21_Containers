#include "main_test.h"

TEST(Queue, Constructor_Default) {
  s21::queue<int> int_q;
  s21::queue<double> double_q;
  EXPECT_EQ(int_q.empty(), 1);
  EXPECT_EQ(double_q.empty(), 1);
}

TEST(Queue, Constructor_Initializer) {
  s21::queue<int> int_q = {1, 2, 3, 4};
  EXPECT_EQ(int_q.front(), 1);
  EXPECT_EQ(int_q.back(), 4);
  EXPECT_EQ(int_q.size(), size_t(4));
  EXPECT_EQ(int_q.empty(), false);
}

TEST(Queue, Copy) {
  s21::queue<char> char_q1 = {'a', 'b', 'c', 'd'};
  s21::queue<char> char_q2 = char_q1;

  EXPECT_EQ(char_q1.size(), char_q2.size());

  for (auto i = 0; i < 4; i++) {
    EXPECT_EQ(char_q1.front(), char_q2.front());
    EXPECT_EQ(char_q1.size(), char_q2.size());
    char_q1.pop(), char_q2.pop();
  }
}

TEST(Queue, Constructor_Move) {
  s21::queue<char> char_q1 = {'a', 'b', 'c', 'd'};
  s21::queue<char> char_q2 = std::move(char_q1);
  s21::queue<char> char_q3 = {'a', 'b', 'c', 'd'};

  EXPECT_EQ(char_q2.size(), char_q3.size());
  EXPECT_EQ(char_q1.size(), size_t(0));
  EXPECT_EQ(char_q1.empty(), true);
  for (auto i = 0; i < 4; i++) {
    EXPECT_EQ(char_q3.front(), char_q2.front());
    EXPECT_EQ(char_q3.size(), char_q2.size());
    char_q3.pop(), char_q2.pop();
  }
}

TEST(Queue, Push) {
  s21::queue<int> int_q;
  int_q.push(5);
  EXPECT_EQ(int_q.back(), 5);
  int_q.push(0);
  EXPECT_EQ(int_q.back(), 0);
  EXPECT_EQ(int_q.front(), 5);
  EXPECT_EQ(int_q.size(), 2);
}

TEST(Queue, Pop) {
  s21::queue<int> int_q;
  EXPECT_EQ(int_q.empty(), 1);
  int_q.push(5);
  EXPECT_EQ(int_q.empty(), 0);
  EXPECT_EQ(int_q.front(), 5);
  EXPECT_EQ(int_q.back(), 5);
  int_q.push(0);
  EXPECT_EQ(int_q.front(), 5);
  EXPECT_EQ(int_q.back(), 0);
  EXPECT_EQ(int_q.size(), 2);
  int_q.pop();
  EXPECT_EQ(int_q.size(), 1);
}

TEST(Queue, Swap) {
  s21::queue<std::string> string_q1 = {"Breathe", "Sunflower", "Rainbow"};
  s21::queue<std::string> string_q2 = {"Three to the right",
                                       "Four to the left"};
  s21::queue<std::string> string_q3 = {"Breathe", "Sunflower", "Rainbow"};
  s21::queue<std::string> string_q4 = {"Three to the right",
                                       "Four to the left"};

  string_q1.swap(string_q2);

  EXPECT_EQ(string_q1.size(), string_q4.size());
  EXPECT_EQ(string_q2.size(), string_q3.size());
  for (auto i = 0; i < 3; i++) {
    EXPECT_EQ(string_q3.front(), string_q2.front());
    EXPECT_EQ(string_q3.size(), string_q2.size());
    string_q3.pop(), string_q2.pop();
  }
  for (auto i = 0; i < 2; i++) {
    EXPECT_EQ(string_q1.front(), string_q4.front());
    EXPECT_EQ(string_q1.size(), string_q4.size());
    string_q1.pop(), string_q4.pop();
  }
}

TEST(Insert_Many_Back, Queue_1) {
  s21::queue<int> int_q;
  int_q.push(1);
  int_q.push(2);
  int_q.insert_many_back(3, 4);
  EXPECT_EQ(int_q.size(), 4);
  EXPECT_EQ(int_q.back(), 4);
}

TEST(Insert_Many_Back, Queue_2) {
  s21::queue<int> int_q;
  int_q.push(1);
  int_q.push(2);
  int_q.insert_many_back();
  EXPECT_EQ(int_q.size(), 2);
  EXPECT_EQ(int_q.back(), 2);
}

TEST(Insert_Many_Back, Queue_3) {
  s21::queue<int> int_q;
  int_q.push(1);
  int_q.push(2);
  int_q.insert_many_back(3);
  EXPECT_EQ(int_q.size(), 3);
  EXPECT_EQ(int_q.back(), 3);
}

TEST(Insert_Many_Back, Queue_4) {
  s21::queue<int> int_q;
  int_q.push(1);
  int_q.push(2);
  int_q.insert_many_back(-2147483648);
  EXPECT_EQ(int_q.size(), 3);
  EXPECT_EQ(int_q.back(), -2147483648);
}

TEST(Insert_Many_Back, Queue_5) {
  s21::queue<int> int_q;
  int_q.push(1);
  int_q.push(2);
  int_q.insert_many_back(
      3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22,
      23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40,
      41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58,
      59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76,
      77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94,
      95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110,
      111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125,
      126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140,
      141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155,
      156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170,
      171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185,
      186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200,
      201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215,
      216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230,
      231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 244, 245,
      246, 247, 248, 249, 250, 251, 252, 253, 254, 255, 256, 257);
  EXPECT_EQ(int_q.back(), 257);
  EXPECT_EQ(int_q.size(), 257);
}

TEST(Insert_Many_Back, Queue_6) {
  s21::queue<int> int_q;
  int_q.push(1);
  int_q.push(2);
  int_q.insert_many_back(3, 4);
  int_q.insert_many_back(5, 6);
  EXPECT_EQ(int_q.size(), 6);
  EXPECT_EQ(int_q.back(), 6);
  int_q.pop();
  int_q.pop();
  EXPECT_EQ(int_q.size(), 4);
  EXPECT_EQ(int_q.front(), 3);
}

TEST(Insert_Many_Back, Queue_7) {
  s21::queue<int> int_q;
  int_q.push(1);
  int_q.push(2);
  int i = 4;
  int_q.insert_many_back(3, i);
  EXPECT_EQ(int_q.size(), 4);
  EXPECT_EQ(int_q.back(), 4);
}

TEST(Queue, Move_Assignment) {
  s21::queue<int> int_q1;
  s21::queue<int> int_q2;
  int_q2.push(1);
  int_q2.push(1);
  int_q1.push(1);
  int_q1 = std::move(int_q2);
  EXPECT_EQ(int_q1.size(), 2);
}
