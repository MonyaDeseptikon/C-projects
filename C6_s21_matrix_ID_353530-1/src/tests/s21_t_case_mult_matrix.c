#include <check.h>

#include "s21_tests.h"

START_TEST(test_mult_matrix) {
  s21_matrix A = {0}, B = {0}, C = {0}, res = {0};

  s21_create_matrix(3, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 5;
  A.matrix[2][0] = 3;
  A.matrix[2][1] = 6;

  s21_create_matrix(2, 3, &B);
  B.matrix[0][0] = 1;
  B.matrix[0][1] = -1;
  B.matrix[0][2] = 1;
  B.matrix[1][0] = 2;
  B.matrix[1][1] = 3;
  B.matrix[1][2] = 4;

  s21_create_matrix(3, 3, &C);
  C.matrix[0][0] = 9;
  C.matrix[0][1] = 11;
  C.matrix[0][2] = 17;
  C.matrix[1][0] = 12;
  C.matrix[1][1] = 13;
  C.matrix[1][2] = 22;
  C.matrix[2][0] = 15;
  C.matrix[2][1] = 15;
  C.matrix[2][2] = 27;

  ck_assert_int_eq(s21_mult_matrix(&A, &B, &res), OK);

  ck_assert_int_eq(s21_eq_matrix(&res, &C), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_mult_matrix_2) {
  s21_matrix A = {0}, B = {0}, C = {0}, res = {0};

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 8;
  A.matrix[1][1] = 8;

  s21_create_matrix(2, 1, &B);
  B.matrix[0][0] = 1;
  B.matrix[1][0] = 5;

  s21_create_matrix(2, 1, &C);
  C.matrix[0][0] = 21;
  C.matrix[1][0] = 48;

  ck_assert_int_eq(s21_mult_matrix(&A, &B, &res), OK);

  ck_assert_int_eq(s21_eq_matrix(&res, &C), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_mult_matrix_error) {
  s21_matrix A = {0}, B = {0}, res = {0};

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 8;
  A.matrix[1][1] = 8;

  s21_create_matrix(2, 1, &B);
  B.matrix[0][0] = 1;
  B.matrix[1][0] = 5;

  ck_assert_int_eq(s21_mult_matrix(&B, &A, &res), CALCULATE_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_mult_matrix_error_2) {
  s21_matrix A = {0}, B = {0};

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 8;
  A.matrix[1][1] = 8;

  s21_create_matrix(2, 1, &B);
  B.matrix[0][0] = 1;
  B.matrix[1][0] = 5;

  ck_assert_int_eq(s21_mult_matrix(&B, &A, NULL), INCORRECT_MATRIX);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_mult_matrix_error_3) {
  s21_matrix A = {0};

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 8;
  A.matrix[1][1] = 8;

  ck_assert_int_eq(s21_mult_matrix(&A, NULL, NULL), INCORRECT_MATRIX);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_mult_matrix_error_4) {
  s21_matrix A = {0};

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 8;
  A.matrix[1][1] = 8;

  ck_assert_int_eq(s21_mult_matrix(NULL, &A, NULL), INCORRECT_MATRIX);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_mult_matrix_inf_1) {
  s21_matrix A = {0}, B = {0}, res = {0};

  s21_create_matrix(3, 2, &A);
  A.matrix[0][0] = DBL_MAX;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 5;
  A.matrix[2][0] = 3;
  A.matrix[2][1] = 6;

  s21_create_matrix(2, 3, &B);
  B.matrix[0][0] = 2.0;
  B.matrix[0][1] = -1;
  B.matrix[0][2] = 1;
  B.matrix[1][0] = 2;
  B.matrix[1][1] = 3;
  B.matrix[1][2] = 4;

  ck_assert_int_eq(s21_mult_matrix(&A, &B, &res), CALCULATE_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_mult_matrix_inf_2) {
  s21_matrix A = {0}, B = {0}, res = {0};

  s21_create_matrix(3, 2, &A);
  A.matrix[0][0] = DBL_MAX;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 5;
  A.matrix[2][0] = 3;
  A.matrix[2][1] = 6;

  s21_create_matrix(2, 3, &B);
  B.matrix[0][0] = -2;
  B.matrix[0][1] = -1;
  B.matrix[0][2] = 1;
  B.matrix[1][0] = 2;
  B.matrix[1][1] = 3;
  B.matrix[1][2] = 4;

  ck_assert_int_eq(s21_mult_matrix(&A, &B, &res), CALCULATE_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_mult_matrix_nan) {
  s21_matrix A = {0}, B = {0}, res = {0};

  s21_create_matrix(3, 2, &A);
  A.matrix[0][0] = INFINITY * 2.0;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 5;
  A.matrix[2][0] = 3;
  A.matrix[2][1] = 6;

  s21_create_matrix(2, 3, &B);
  B.matrix[0][0] = 0.0;
  B.matrix[0][1] = -1;
  B.matrix[0][2] = 1;
  B.matrix[1][0] = 2;
  B.matrix[1][1] = 3;
  B.matrix[1][2] = 4;

  ck_assert_int_eq(s21_mult_matrix(&A, &B, &res), CALCULATE_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&res);
}
END_TEST

TCase* s21_t_case_mult_matrix(void) {
  TCase* t_case = tcase_create("mult_matrix");
  tcase_add_test(t_case, test_mult_matrix);
  tcase_add_test(t_case, test_mult_matrix_2);
  tcase_add_test(t_case, test_mult_matrix_error);
  tcase_add_test(t_case, test_mult_matrix_error_2);
  tcase_add_test(t_case, test_mult_matrix_error_3);
  tcase_add_test(t_case, test_mult_matrix_error_4);
  tcase_add_test(t_case, test_mult_matrix_inf_1);
  tcase_add_test(t_case, test_mult_matrix_inf_2);
  tcase_add_test(t_case, test_mult_matrix_nan);

  return t_case;
}