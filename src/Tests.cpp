#include <gtest/gtest.h>

#include "./s21_matrix_oop.h"

int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return (RUN_ALL_TESTS());
}

TEST(EqualMatrix, not_eq1) {
  S21Matrix matrix1(3, 3);
  S21Matrix matrix2(3, 3);
  matrix1(0, 0) = 1;

  EXPECT_FALSE(matrix1.EqMatrix(matrix2));
}

TEST(EqualMatrix, eq_1) {
  S21Matrix matrix1(3, 3);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(0, 2) = 3;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 0;
  matrix1(1, 2) = 6;
  matrix1(2, 0) = 7;
  matrix1(2, 1) = 8;
  matrix1(2, 2) = 9;

  S21Matrix matrix2(3, 3);
  matrix2(0, 0) = 7;
  matrix2(0, 1) = 8;
  matrix2(0, 2) = 8;
  matrix2(1, 0) = 9;
  matrix2(1, 1) = 10;
  matrix2(1, 2) = 10;
  matrix2(2, 0) = 11;
  matrix2(2, 1) = 12;
  matrix2(2, 2) = 10;

  EXPECT_EQ(matrix1.EqMatrix(matrix2), 0);
}

TEST(EqualMatrix, eq_2) {
  S21Matrix matrix1(3, 3);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(0, 2) = 3;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 0;
  matrix1(1, 2) = 6;
  matrix1(2, 0) = 7;
  matrix1(2, 1) = 8;
  matrix1(2, 2) = 9;

  S21Matrix matrix2(3, 3);
  matrix2(0, 0) = 1;
  matrix2(0, 1) = 2;
  matrix2(0, 2) = 3;
  matrix2(1, 0) = 4;
  matrix2(1, 1) = 0;
  matrix2(1, 2) = 6;
  matrix2(2, 0) = 7;
  matrix2(2, 1) = 8;
  matrix2(2, 2) = 9;

  EXPECT_EQ(matrix1 == matrix2, 1);
}

TEST(SumMatrix, sum_1) {
  S21Matrix matrix1(3, 3);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(0, 2) = 3;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 0;
  matrix1(1, 2) = 6;
  matrix1(2, 0) = 7;
  matrix1(2, 1) = 8;
  matrix1(2, 2) = 9;

  S21Matrix matrix2(3, 3);
  matrix2(0, 0) = 7;
  matrix2(0, 1) = 8;
  matrix2(0, 2) = 8;
  matrix2(1, 0) = 9;
  matrix2(1, 1) = 10;
  matrix2(1, 2) = 10;
  matrix2(2, 0) = 11;
  matrix2(2, 1) = 12;
  matrix2(2, 2) = 10;

  matrix1.SumMatrix(matrix2);
  EXPECT_EQ(matrix1(0, 0), 8);
  EXPECT_EQ(matrix1(0, 1), 10);
  EXPECT_EQ(matrix1(0, 2), 11);
  EXPECT_EQ(matrix1(1, 0), 13);
  EXPECT_EQ(matrix1(1, 1), 10);
  EXPECT_EQ(matrix1(1, 2), 16);
  EXPECT_EQ(matrix1(2, 0), 18);
  EXPECT_EQ(matrix1(2, 1), 20);
  EXPECT_EQ(matrix1(2, 2), 19);
}

TEST(SumMatrix, sum_2) {
  S21Matrix matrix1(2, 2);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 0;

  S21Matrix matrix2(1, 1);
  matrix2(0, 0) = 7;

  EXPECT_THROW(matrix1.SumMatrix(matrix2), std::logic_error);
}

TEST(SumMatrix, sum_3) {
  S21Matrix matrix1(3, 3);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(0, 2) = 3;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 0;
  matrix1(1, 2) = 6;
  matrix1(2, 0) = 7;
  matrix1(2, 1) = 8;
  matrix1(2, 2) = 9;

  S21Matrix matrix2(3, 3);
  matrix2(0, 0) = 7;
  matrix2(0, 1) = 8;
  matrix2(0, 2) = 8;
  matrix2(1, 0) = 9;
  matrix2(1, 1) = 10;
  matrix2(1, 2) = 10;
  matrix2(2, 0) = 11;
  matrix2(2, 1) = 12;
  matrix2(2, 2) = 10;

  matrix1 += matrix2;

  EXPECT_EQ(matrix1(0, 0), 8);
  EXPECT_EQ(matrix1(0, 1), 10);
  EXPECT_EQ(matrix1(0, 2), 11);
  EXPECT_EQ(matrix1(1, 0), 13);
  EXPECT_EQ(matrix1(1, 1), 10);
  EXPECT_EQ(matrix1(1, 2), 16);
  EXPECT_EQ(matrix1(2, 0), 18);
  EXPECT_EQ(matrix1(2, 1), 20);
  EXPECT_EQ(matrix1(2, 2), 19);
}

TEST(SumMatrix, sum_4) {
  S21Matrix matrix1(3, 3);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(0, 2) = 3;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 0;
  matrix1(1, 2) = 6;
  matrix1(2, 0) = 7;
  matrix1(2, 1) = 8;
  matrix1(2, 2) = 9;

  S21Matrix matrix2(3, 3);
  matrix2(0, 0) = 7;
  matrix2(0, 1) = 8;
  matrix2(0, 2) = 8;
  matrix2(1, 0) = 9;
  matrix2(1, 1) = 10;
  matrix2(1, 2) = 10;
  matrix2(2, 0) = 11;
  matrix2(2, 1) = 12;
  matrix2(2, 2) = 10;

  S21Matrix result(3, 3);
  result = matrix1 + matrix2;

  EXPECT_EQ(result(0, 0), 8);
  EXPECT_EQ(result(0, 1), 10);
  EXPECT_EQ(result(0, 2), 11);
  EXPECT_EQ(result(1, 0), 13);
  EXPECT_EQ(result(1, 1), 10);
  EXPECT_EQ(result(1, 2), 16);
  EXPECT_EQ(result(2, 0), 18);
  EXPECT_EQ(result(2, 1), 20);
  EXPECT_EQ(result(2, 2), 19);
}

TEST(SubMatrix, sub_1) {
  S21Matrix matrix1(2, 2);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 0;

  S21Matrix matrix2(2, 2);
  matrix2(0, 0) = 7;
  matrix2(0, 1) = 10;
  matrix2(1, 0) = 7;
  matrix2(1, 1) = 10;

  matrix1.SubMatrix(matrix2);
  EXPECT_EQ(matrix1(0, 0), -6);
  EXPECT_EQ(matrix1(0, 1), -8);
  EXPECT_EQ(matrix1(1, 0), -3);
  EXPECT_EQ(matrix1(1, 1), -10);
}

TEST(SubMatrix, sub_2) {
  S21Matrix matrix1(2, 2);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 0;

  S21Matrix matrix2(1, 1);
  matrix2(0, 0) = 7;

  EXPECT_THROW(matrix1.SubMatrix(matrix2), std::logic_error);
}

TEST(SubMatrix, sub_3) {
  S21Matrix matrix1(2, 2);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 0;

  S21Matrix matrix2(2, 2);
  matrix2(0, 0) = 7;
  matrix2(0, 1) = 10;
  matrix2(1, 0) = 7;
  matrix2(1, 1) = 10;

  matrix1 -= matrix2;
  EXPECT_EQ(matrix1(0, 0), -6);
  EXPECT_EQ(matrix1(0, 1), -8);
  EXPECT_EQ(matrix1(1, 0), -3);
  EXPECT_EQ(matrix1(1, 1), -10);
}

TEST(SubMatrix, sub_4) {
  S21Matrix matrix1(2, 2);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 0;

  S21Matrix matrix2(2, 2);
  matrix2(0, 0) = 7;
  matrix2(0, 1) = 10;
  matrix2(1, 0) = 7;
  matrix2(1, 1) = 10;

  S21Matrix result(2, 2);
  result = matrix1 - matrix2;
  EXPECT_EQ(result(0, 0), -6);
  EXPECT_EQ(result(0, 1), -8);
  EXPECT_EQ(result(1, 0), -3);
  EXPECT_EQ(result(1, 1), -10);
}

TEST(MulNumber, MN_1) {
  S21Matrix matrix1(2, 2);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 0;

  int num = 4;
  matrix1.MulNumber(num);
  EXPECT_EQ(matrix1(0, 0), 4);
  EXPECT_EQ(matrix1(0, 1), 8);
  EXPECT_EQ(matrix1(1, 0), 16);
  EXPECT_EQ(matrix1(1, 1), 0);
}

TEST(MulNumber, MN_2) {
  S21Matrix matrix1(2, 2);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 0;

  int num = 4;
  matrix1 *= num;
  EXPECT_EQ(matrix1(0, 0), 4);
  EXPECT_EQ(matrix1(0, 1), 8);
  EXPECT_EQ(matrix1(1, 0), 16);
  EXPECT_EQ(matrix1(1, 1), 0);
}

TEST(MulNumber, MN_3) {
  S21Matrix matrix1(2, 2);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 0;

  int num = 4;
  S21Matrix result;
  result = matrix1 * num;
  EXPECT_EQ(result(0, 0), 4);
  EXPECT_EQ(result(0, 1), 8);
  EXPECT_EQ(result(1, 0), 16);
  EXPECT_EQ(result(1, 1), 0);
}

TEST(MulMatrix, MM_1) {
  S21Matrix matrix1(2, 2);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 0;

  S21Matrix matrix2(2, 2);
  matrix2(0, 0) = 7;
  matrix2(0, 1) = 10;
  matrix2(1, 0) = 7;
  matrix2(1, 1) = 10;

  matrix1.MulMatrix(matrix2);
  EXPECT_EQ(matrix1(0, 0), 21);
  EXPECT_EQ(matrix1(0, 1), 30);
  EXPECT_EQ(matrix1(1, 0), 28);
  EXPECT_EQ(matrix1(1, 1), 40);
}

TEST(MulMatrix, MM_2) {
  S21Matrix matrix1(2, 2);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 0;

  S21Matrix matrix2(3, 2);
  matrix2(0, 0) = 7;
  matrix2(0, 1) = 10;
  matrix2(1, 0) = 7;
  matrix2(1, 1) = 10;
  matrix2(2, 0) = 7;
  matrix2(2, 1) = 10;

  EXPECT_THROW(matrix1.SubMatrix(matrix2), std::logic_error);
}

TEST(MulMatrix, MM_3) {
  S21Matrix matrix1(2, 2);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 0;

  S21Matrix matrix2(2, 2);
  matrix2(0, 0) = 7;
  matrix2(0, 1) = 10;
  matrix2(1, 0) = 7;
  matrix2(1, 1) = 10;

  matrix1 *= matrix2;
  EXPECT_EQ(matrix1(0, 0), 21);
  EXPECT_EQ(matrix1(0, 1), 30);
  EXPECT_EQ(matrix1(1, 0), 28);
  EXPECT_EQ(matrix1(1, 1), 40);
}

TEST(MulMatrix, MM_4) {
  S21Matrix matrix1(2, 2);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 0;

  S21Matrix matrix2(2, 2);
  matrix2(0, 0) = 7;
  matrix2(0, 1) = 10;
  matrix2(1, 0) = 7;
  matrix2(1, 1) = 10;

  S21Matrix result;
  result = matrix1 * matrix2;
  EXPECT_EQ(result(0, 0), 21);
  EXPECT_EQ(result(0, 1), 30);
  EXPECT_EQ(result(1, 0), 28);
  EXPECT_EQ(result(1, 1), 40);
}

TEST(Select, Sel_1) {
  S21Matrix matrix1(2, 2);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 0;

  EXPECT_THROW(matrix1(4, 1) = 0, std::logic_error);
}

TEST(Inverse, Inv_1) {
  S21Matrix matrix1(3, 3);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(0, 2) = 3;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 5;
  matrix1(1, 2) = 6;
  matrix1(2, 0) = 7;
  matrix1(2, 1) = 8;
  matrix1(2, 2) = 9;

  EXPECT_THROW(matrix1.InverseMatrix(), std::logic_error);
}

TEST(Inverse, Inv_2) {
  S21Matrix matrix1(2, 3);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(0, 2) = 3;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 5;
  matrix1(1, 2) = 6;

  EXPECT_THROW(matrix1.InverseMatrix(), std::logic_error);
}

TEST(Inverse, Inv_3) {
  S21Matrix matrix1(0, 0);

  EXPECT_THROW(matrix1.InverseMatrix(), std::logic_error);
}

TEST(Inverse, Inv_4) {
  S21Matrix matrix1(1, 2);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  EXPECT_THROW(matrix1.InverseMatrix(), std::logic_error);
}

TEST(Inverse, Inv_5) {
  S21Matrix matrix1(2, 2);
  matrix1(0, 0) = 1;
  matrix1(0, 1) = 2;
  matrix1(1, 0) = 4;
  matrix1(1, 1) = 0;
  S21Matrix result = matrix1.InverseMatrix();
  EXPECT_EQ(result(0, 0), 0);
  EXPECT_EQ(result(0, 1), 0.25);
  EXPECT_EQ(result(1, 0), 0.5);
  EXPECT_EQ(result(1, 1), -0.125);
}
