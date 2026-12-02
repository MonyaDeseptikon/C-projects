#include <check.h>

#include "s21_tests.h"

START_TEST(test_inverse_matrix_1) {
  s21_matrix A, res, original;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 2;
  A.matrix[0][1] = 5;
  A.matrix[0][2] = 7;
  A.matrix[1][0] = 6;
  A.matrix[1][1] = 3;
  A.matrix[1][2] = 4;
  A.matrix[2][0] = 5;
  A.matrix[2][1] = -2;
  A.matrix[2][2] = -3;

  s21_create_matrix(3, 3, &original);
  original.matrix[0][0] = 1;
  original.matrix[0][1] = -1;
  original.matrix[0][2] = 1;
  original.matrix[1][0] = -38;
  original.matrix[1][1] = 41;
  original.matrix[1][2] = -34;
  original.matrix[2][0] = 27;
  original.matrix[2][1] = -29;
  original.matrix[2][2] = 24;

  ck_assert_int_eq(s21_inverse_matrix(&A, &res), OK);

  ck_assert_int_eq(s21_eq_matrix(&res, &original), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&res);
  s21_remove_matrix(&original);
}
END_TEST

START_TEST(test_inverse_matrix_2) {
  s21_matrix A;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 2;
  A.matrix[0][1] = 5;
  A.matrix[0][2] = 7;
  A.matrix[1][0] = 6;
  A.matrix[1][1] = 3;
  A.matrix[1][2] = 4;
  A.matrix[2][0] = 5;
  A.matrix[2][1] = -2;
  A.matrix[2][2] = -3;

  ck_assert_int_eq(s21_inverse_matrix(&A, NULL), INCORRECT_MATRIX);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_matrix_3) {
  s21_matrix A, res;

  s21_create_matrix(2, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;

  ck_assert_int_eq(s21_inverse_matrix(&A, &res), CALCULATE_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_matrix_4) {
  s21_matrix res;

  ck_assert_int_eq(s21_inverse_matrix(NULL, &res), INCORRECT_MATRIX);
}
END_TEST

START_TEST(test_inverse_matrix_5) {
  s21_matrix A, res, original;

  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 2;

  s21_create_matrix(1, 1, &original);
  original.matrix[0][0] = 0.5;

  ck_assert_int_eq(s21_inverse_matrix(&A, &res), OK);
  ck_assert_int_eq(s21_eq_matrix(&res, &original), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&res);
  s21_remove_matrix(&original);
}
END_TEST

START_TEST(test_inverse_fractions) {
  s21_matrix A, res;

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 0.5;
  A.matrix[0][1] = -1.5;
  A.matrix[1][0] = 2.0;
  A.matrix[1][1] = 3.0;

  ck_assert_int_eq(s21_inverse_matrix(&A, &res), OK);

  ck_assert_double_eq_tol(res.matrix[0][0], 0.666667, EPS);
  ck_assert_double_eq_tol(res.matrix[0][1], 0.333333, EPS);
  ck_assert_double_eq_tol(res.matrix[1][0], -0.444444, EPS);
  ck_assert_double_eq_tol(res.matrix[1][1], 0.111111, EPS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_inverse_singular) {
  s21_matrix A, res;

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 4;

  ck_assert_int_eq(s21_inverse_matrix(&A, &res), CALCULATE_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_matrix_6) {
  s21_matrix A, res;

  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 0;

  ck_assert_int_eq(s21_inverse_matrix(&A, &res), CALCULATE_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_matrix_7) {
  s21_matrix A, res;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;
  A.matrix[2][0] = 7;
  A.matrix[2][1] = 8;
  A.matrix[2][2] = 9;

  ck_assert_int_eq(s21_inverse_matrix(&A, &res), CALCULATE_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

TCase* s21_t_case_inverse(void) {
  TCase* t_case = tcase_create("inverse");
  tcase_add_test(t_case, test_inverse_matrix_1);
  tcase_add_test(t_case, test_inverse_matrix_2);
  tcase_add_test(t_case, test_inverse_matrix_3);
  tcase_add_test(t_case, test_inverse_matrix_4);
  tcase_add_test(t_case, test_inverse_matrix_5);
  tcase_add_test(t_case, test_inverse_fractions);
  tcase_add_test(t_case, test_inverse_singular);
  tcase_add_test(t_case, test_inverse_matrix_6);
  tcase_add_test(t_case, test_inverse_matrix_7);

  return t_case;
}