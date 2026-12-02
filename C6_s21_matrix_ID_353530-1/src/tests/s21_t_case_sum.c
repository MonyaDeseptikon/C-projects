#include <check.h>

#include "s21_tests.h"
// #include <math.h>

START_TEST(test_sum_matrix) {
  s21_matrix A, B, C, res = {0};

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  s21_create_matrix(2, 2, &B);
  B.matrix[0][0] = 1;
  B.matrix[0][1] = 2;
  B.matrix[1][0] = 3;
  B.matrix[1][1] = 4;

  s21_create_matrix(2, 2, &C);
  C.matrix[0][0] = 2;
  C.matrix[0][1] = 4;
  C.matrix[1][0] = 6;
  C.matrix[1][1] = 8;

  ck_assert_int_eq(s21_sum_matrix(&A, &B, &res), OK);

  ck_assert_int_eq(s21_eq_matrix(&res, &C), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_sum_matrix_error) {
  int code = s21_sum_matrix(NULL, NULL, NULL);
  ck_assert_int_eq(code, INCORRECT_MATRIX);
}
END_TEST

START_TEST(test_sum_matrix_error_2) {
  s21_matrix A = {0};
  s21_create_matrix(2, 2, &A);
  int code = s21_sum_matrix(&A, NULL, NULL);
  ck_assert_int_eq(code, INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_sum_matrix_error_3) {
  s21_matrix A, B, res = {0};
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 2, &B);
  int code = s21_sum_matrix(&A, &B, &res);
  ck_assert_int_eq(code, CALCULATE_ERROR);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sum_matrix_error_4) {
  s21_matrix A, B, res = {0};
  s21_create_matrix(3, 2, &A);
  s21_create_matrix(2, 2, &B);
  int code = s21_sum_matrix(&A, &B, &res);
  ck_assert_int_eq(code, CALCULATE_ERROR);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sum_matrix_error_5) {
  s21_matrix A, B = {0};
  s21_create_matrix(3, 2, &A);
  s21_create_matrix(2, 2, &B);

  int code = s21_sum_matrix(&A, &B, NULL);
  ck_assert_int_eq(code, INCORRECT_MATRIX);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sum_matrix_error_6) {
  s21_matrix A, B, res = {0};
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 1, &B);

  int code = s21_sum_matrix(&A, &B, &res);
  ck_assert_int_eq(code, CALCULATE_ERROR);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sum_matrix_inf) {
  s21_matrix A, B, res = {0};

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = DBL_MAX;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  s21_create_matrix(2, 2, &B);
  B.matrix[0][0] = DBL_MAX;
  B.matrix[0][1] = 2;
  B.matrix[1][0] = 3;
  B.matrix[1][1] = 4;

  ck_assert_int_eq(s21_sum_matrix(&A, &B, &res), CALCULATE_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&res);
}
END_TEST

TCase* s21_t_case_sum(void) {
  TCase* t_case = tcase_create("matrix_sum");
  tcase_add_test(t_case, test_sum_matrix);
  tcase_add_test(t_case, test_sum_matrix_error);
  tcase_add_test(t_case, test_sum_matrix_error_2);
  tcase_add_test(t_case, test_sum_matrix_error_3);
  tcase_add_test(t_case, test_sum_matrix_error_4);
  tcase_add_test(t_case, test_sum_matrix_error_5);
  tcase_add_test(t_case, test_sum_matrix_error_6);
  tcase_add_test(t_case, test_sum_matrix_inf);

  return t_case;
}