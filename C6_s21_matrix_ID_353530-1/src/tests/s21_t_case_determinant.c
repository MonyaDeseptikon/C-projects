#include <check.h>

#include "s21_tests.h"

START_TEST(test_determinant_1) {
  s21_matrix A;
  double res = 0, original = -2;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  ck_assert_int_eq(s21_determinant(&A, &res), OK);

  ck_assert_double_eq_tol(res, original, EPS);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_2) {
  s21_matrix A;
  double res = 0, original = 0;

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

  ck_assert_int_eq(s21_determinant(&A, &res), OK);

  ck_assert_double_eq_tol(res, original, EPS);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_3) {
  s21_matrix A;
  double res = 0, original = 3;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 0;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;
  A.matrix[2][0] = 7;
  A.matrix[2][1] = 8;
  A.matrix[2][2] = 9;

  ck_assert_int_eq(s21_determinant(&A, &res), OK);

  ck_assert_double_eq_tol(res, original, EPS);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_4) {
  s21_matrix A;
  double res = 0, original = 84;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 0;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 0;
  A.matrix[1][1] = 0;
  A.matrix[1][2] = 6;
  A.matrix[2][0] = 7;
  A.matrix[2][1] = 8;
  A.matrix[2][2] = 9;

  ck_assert_int_eq(s21_determinant(&A, &res), OK);
  ck_assert_double_eq_tol(res, original, EPS);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_5) {
  s21_matrix A;
  double res = 0, original = -1;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 1;
  A.matrix[0][2] = 1;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 2;
  A.matrix[1][2] = 3;
  A.matrix[2][0] = 4;
  A.matrix[2][1] = 5;
  A.matrix[2][2] = 6;

  ck_assert_int_eq(s21_determinant(&A, &res), OK);
  ck_assert_double_eq_tol(res, original, EPS);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_6) {
  s21_matrix A;
  double res = 0;

  s21_create_matrix(3, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 1;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 2;
  A.matrix[2][0] = 4;
  A.matrix[2][1] = 5;

  ck_assert_int_eq(s21_determinant(&A, &res), CALCULATE_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_7) {
  s21_matrix A;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 1;
  A.matrix[0][2] = 1;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 2;
  A.matrix[1][2] = 3;
  A.matrix[2][0] = 4;
  A.matrix[2][1] = 5;
  A.matrix[2][2] = 6;

  ck_assert_int_eq(s21_determinant(&A, NULL), INCORRECT_MATRIX);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_8) {
  ck_assert_int_eq(s21_determinant(NULL, NULL), INCORRECT_MATRIX);
}
END_TEST

START_TEST(test_determinant_zero_row) {
  s21_matrix A;
  double res = 1.0;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 0;
  A.matrix[0][1] = 0;
  A.matrix[0][2] = 0;
  A.matrix[1][0] = 1;
  A.matrix[1][1] = 2;
  A.matrix[1][2] = 3;
  A.matrix[2][0] = 4;
  A.matrix[2][1] = 5;
  A.matrix[2][2] = 6;

  ck_assert_int_eq(s21_determinant(&A, &res), OK);
  ck_assert_double_eq_tol(res, 0.0, EPS);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_duplicate_rows) {
  s21_matrix A;
  double res = 1.0;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 1;
  A.matrix[1][1] = 2;
  A.matrix[1][2] = 3;
  A.matrix[2][0] = 4;
  A.matrix[2][1] = 5;
  A.matrix[2][2] = 6;

  ck_assert_int_eq(s21_determinant(&A, &res), OK);
  ck_assert_double_eq_tol(res, 0.0, EPS);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_identity) {
  s21_matrix A;
  double res = 0.0;

  s21_create_matrix(4, 4, &A);
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      A.matrix[i][j] = (i == j) ? 1.0 : 0.0;
    }
  }

  ck_assert_int_eq(s21_determinant(&A, &res), OK);
  ck_assert_double_eq_tol(res, 1.0, EPS);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_upper_triangular) {
  s21_matrix A;
  double res = 0.0;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 2;
  A.matrix[0][1] = 3;
  A.matrix[0][2] = 1;
  A.matrix[1][0] = 0;
  A.matrix[1][1] = 4;
  A.matrix[1][2] = 5;
  A.matrix[2][0] = 0;
  A.matrix[2][1] = 0;
  A.matrix[2][2] = 6;

  ck_assert_int_eq(s21_determinant(&A, &res), OK);
  ck_assert_double_eq_tol(res, 2 * 4 * 6, EPS);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_1x1) {
  s21_matrix A;
  double res = 0.0;

  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 42.0;

  ck_assert_int_eq(s21_determinant(&A, &res), OK);
  ck_assert_double_eq_tol(res, 42.0, EPS);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_negative_fractions) {
  s21_matrix A;
  double res = 0.0;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = -1.5;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.5;
  A.matrix[1][0] = 4.25;
  A.matrix[1][1] = -5.0;
  A.matrix[1][2] = 6.0;
  A.matrix[2][0] = 7.75;
  A.matrix[2][1] = 8.0;
  A.matrix[2][2] = -9.0;

  ck_assert_int_eq(s21_determinant(&A, &res), OK);
  ck_assert_double_eq_tol(res, 428.625, EPS);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_tiny_values) {
  s21_matrix A;
  double res = 0.0;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1e-10;
  A.matrix[0][1] = 2e-10;
  A.matrix[0][2] = 3e-10;
  A.matrix[1][0] = 4e-10;
  A.matrix[1][1] = 5e-10;
  A.matrix[1][2] = 6e-10;
  A.matrix[2][0] = 7e-10;
  A.matrix[2][1] = 8e-10;
  A.matrix[2][2] = 9e-10;

  ck_assert_int_eq(s21_determinant(&A, &res), OK);
  ck_assert_double_eq_tol(res, 0.0, 1e-20);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_large_4x4) {
  s21_matrix A;
  double res = 0.0;

  s21_create_matrix(4, 4, &A);
  A.matrix[0][0] = 3;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 0;
  A.matrix[0][3] = 1;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 0;
  A.matrix[1][2] = 1;
  A.matrix[1][3] = 2;
  A.matrix[2][0] = 3;
  A.matrix[2][1] = 0;
  A.matrix[2][2] = 2;
  A.matrix[2][3] = 1;
  A.matrix[3][0] = 9;
  A.matrix[3][1] = 2;
  A.matrix[3][2] = 3;
  A.matrix[3][3] = 1;

  ck_assert_int_eq(s21_determinant(&A, &res), OK);
  ck_assert_double_eq_tol(res, 24.0, EPS);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_almost_identity) {
  s21_matrix A;
  double res = 0.0;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 0.0;
  A.matrix[0][2] = 0.0;
  A.matrix[1][0] = 0.0;
  A.matrix[1][1] = 1.0;
  A.matrix[1][2] = 0.0;
  A.matrix[2][0] = 0.0;
  A.matrix[2][1] = 0.0;
  A.matrix[2][2] = 0.999999;

  ck_assert_int_eq(s21_determinant(&A, &res), OK);
  ck_assert_double_eq_tol(res, 0.999999, EPS);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_dbl_max) {
  s21_matrix A;
  double res = 0;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = DBL_MAX;
  A.matrix[0][1] = DBL_MAX;
  A.matrix[1][0] = DBL_MAX;
  A.matrix[1][1] = DBL_MAX;

  s21_determinant(&A, &res);
  ck_assert_int_eq(s21_determinant(&A, &res), CALCULATE_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_inf) {
  s21_matrix A;
  double res = 0;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = INFINITY;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  s21_determinant(&A, &res);
  ck_assert_int_eq(s21_determinant(&A, &res), CALCULATE_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

TCase* s21_t_case_determinant(void) {
  TCase* t_case = tcase_create("determinant");
  tcase_add_test(t_case, test_determinant_1);
  tcase_add_test(t_case, test_determinant_2);
  tcase_add_test(t_case, test_determinant_3);
  tcase_add_test(t_case, test_determinant_4);
  tcase_add_test(t_case, test_determinant_5);
  tcase_add_test(t_case, test_determinant_6);
  tcase_add_test(t_case, test_determinant_7);
  tcase_add_test(t_case, test_determinant_8);
  tcase_add_test(t_case, test_determinant_zero_row);
  tcase_add_test(t_case, test_determinant_duplicate_rows);
  tcase_add_test(t_case, test_determinant_identity);
  tcase_add_test(t_case, test_determinant_upper_triangular);
  tcase_add_test(t_case, test_determinant_1x1);
  tcase_add_test(t_case, test_determinant_negative_fractions);
  tcase_add_test(t_case, test_determinant_tiny_values);
  tcase_add_test(t_case, test_determinant_large_4x4);
  tcase_add_test(t_case, test_determinant_almost_identity);
  tcase_add_test(t_case, test_determinant_dbl_max);
  tcase_add_test(t_case, test_determinant_inf);

  return t_case;
}