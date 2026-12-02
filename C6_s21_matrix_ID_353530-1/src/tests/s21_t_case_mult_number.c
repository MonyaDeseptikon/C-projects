#include <check.h>

#include "s21_tests.h"

START_TEST(test_mult_number) {
  s21_matrix A = {0}, C = {0}, res = {0};

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;
  s21_create_matrix(2, 2, &C);
  C.matrix[0][0] = 2;
  C.matrix[0][1] = 4;
  C.matrix[1][0] = 6;
  C.matrix[1][1] = 8;

  ck_assert_int_eq(s21_mult_number(&A, 2, &res), OK);
  ck_assert_int_eq(s21_eq_matrix(&res, &C), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_mult_number_error) {
  int code = s21_mult_number(NULL, 2, NULL);
  ck_assert_int_eq(code, INCORRECT_MATRIX);
}
END_TEST

START_TEST(test_mult_number_error_2) {
  s21_matrix A = {0};
  s21_create_matrix(2, 2, &A);
  int code = s21_mult_number(&A, 2, NULL);
  ck_assert_int_eq(code, INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_mult_number_inf_1) {
  s21_matrix A = {0}, res = {0};

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  ck_assert_int_eq(s21_mult_number(&A, INFINITY, &res), CALCULATE_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_mult_number_inf_2) {
  s21_matrix A = {0}, res = {0};

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  ck_assert_int_eq(s21_mult_number(&A, DBL_MAX, &res), CALCULATE_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_mult_number_inf_3) {
  s21_matrix A = {0}, res = {0};

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  ck_assert_int_eq(s21_mult_number(&A, -DBL_MAX, &res), CALCULATE_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_mult_number_nan) {
  s21_matrix A = {0}, res = {0};

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  ck_assert_int_eq(s21_mult_number(&A, NAN, &res), CALCULATE_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&res);
}
END_TEST

TCase* s21_t_case_mult_number(void) {
  TCase* t_case = tcase_create("mult_number");
  tcase_add_test(t_case, test_mult_number);
  tcase_add_test(t_case, test_mult_number_error);
  tcase_add_test(t_case, test_mult_number_error_2);
  tcase_add_test(t_case, test_mult_number_inf_1);
  tcase_add_test(t_case, test_mult_number_inf_2);
  tcase_add_test(t_case, test_mult_number_inf_3);
  tcase_add_test(t_case, test_mult_number_nan);

  return t_case;
}