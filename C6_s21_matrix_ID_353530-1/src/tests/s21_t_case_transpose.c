#include <check.h>

#include "s21_tests.h"

START_TEST(test_transpose_matrix) {
  s21_matrix A, C, res;

  s21_create_matrix(3, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 5;
  A.matrix[2][0] = 3;
  A.matrix[2][1] = 6;

  s21_create_matrix(2, 3, &C);
  C.matrix[0][0] = 1;
  C.matrix[0][1] = 2;
  C.matrix[0][2] = 3;
  C.matrix[1][0] = 4;
  C.matrix[1][1] = 5;
  C.matrix[1][2] = 6;

  ck_assert_int_eq(s21_transpose(&A, &res), OK);

  ck_assert_int_eq(s21_eq_matrix(&res, &C), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_transpose_matrix_2) {
  s21_matrix A, C, res;

  s21_create_matrix(3, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 5;
  A.matrix[2][0] = 3;
  A.matrix[2][1] = 6;

  s21_create_matrix(2, 3, &C);
  C.matrix[0][0] = 1;
  C.matrix[0][1] = 2;
  C.matrix[0][2] = 3;
  C.matrix[1][0] = 4;
  C.matrix[1][1] = 5;
  C.matrix[1][2] = 6;

  ck_assert_int_eq(s21_transpose(&C, &res), OK);

  ck_assert_int_eq(s21_eq_matrix(&res, &A), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_transpose_matrix_3) {
  s21_matrix A, C, res;

  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 1;

  s21_create_matrix(1, 1, &C);
  C.matrix[0][0] = 1;

  ck_assert_int_eq(s21_transpose(&C, &res), OK);

  ck_assert_int_eq(s21_eq_matrix(&res, &A), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_transpose_error) {
  s21_matrix A = {0};

  s21_create_matrix(3, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 5;
  A.matrix[2][0] = 3;
  A.matrix[2][1] = 6;

  ck_assert_int_eq(s21_transpose(&A, NULL), INCORRECT_MATRIX);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_transpose_error_2) {
  s21_matrix res;

  ck_assert_int_eq(s21_transpose(NULL, &res), INCORRECT_MATRIX);
}
END_TEST

TCase* s21_t_case_transpose(void) {
  TCase* t_case = tcase_create("transpose");
  tcase_add_test(t_case, test_transpose_matrix);
  tcase_add_test(t_case, test_transpose_matrix_2);
  tcase_add_test(t_case, test_transpose_matrix_3);
  tcase_add_test(t_case, test_transpose_error);
  tcase_add_test(t_case, test_transpose_error_2);

  return t_case;
}