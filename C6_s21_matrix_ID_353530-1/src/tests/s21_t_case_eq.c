#include "s21_tests.h"

START_TEST(test_eq_matrix_equal) {
  s21_matrix A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  B.matrix[0][0] = 1.0;
  B.matrix[0][1] = 2.0;
  B.matrix[1][0] = 3.0;
  B.matrix[1][1] = 4.0;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), SUCCESS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_equal_eps_success) {
  s21_matrix A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  A.matrix[0][0] = 1.0000001;
  A.matrix[0][1] = 2.0000001;
  A.matrix[1][0] = 3.0000001;
  A.matrix[1][1] = 4.0000001;

  B.matrix[0][0] = 1.0000002;
  B.matrix[0][1] = 2.0000002;
  B.matrix[1][0] = 3.0000002;
  B.matrix[1][1] = 4.0000002;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), SUCCESS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_equal_eps_failure) {
  s21_matrix A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  A.matrix[0][0] = 1.000001;
  A.matrix[0][1] = 2.000001;
  A.matrix[1][0] = 3.000001;
  A.matrix[1][1] = 4.000001;

  B.matrix[0][0] = 1.000002;
  B.matrix[0][1] = 2.000002;
  B.matrix[1][0] = 3.000002;
  B.matrix[1][1] = 4.000002;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_not_equal) {
  s21_matrix A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  B.matrix[0][0] = 1.0;
  B.matrix[0][1] = 2.0;
  B.matrix[1][0] = 3.0;
  B.matrix[1][1] = 5.0;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_diff_size) {
  s21_matrix A, B;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 2, &B);

  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_diff_size_2) {
  s21_matrix A, B;
  s21_create_matrix(3, 2, &A);
  s21_create_matrix(2, 2, &B);

  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_null_1) {
  s21_matrix B;
  s21_create_matrix(2, 2, &B);

  ck_assert_int_eq(s21_eq_matrix(NULL, &B), FAILURE);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_eq_matrix_null_2) {
  s21_matrix A;
  s21_create_matrix(2, 2, &A);

  ck_assert_int_eq(s21_eq_matrix(&A, NULL), FAILURE);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_eq_matrix_null_3) {
  ck_assert_int_eq(s21_eq_matrix(NULL, NULL), FAILURE);
}
END_TEST

TCase* s21_t_case_eq(void) {
  TCase* t_case = tcase_create("matrix_eq");
  tcase_add_test(t_case, test_eq_matrix_equal);
  tcase_add_test(t_case, test_eq_matrix_equal_eps_success);
  tcase_add_test(t_case, test_eq_matrix_equal_eps_failure);
  tcase_add_test(t_case, test_eq_matrix_not_equal);
  tcase_add_test(t_case, test_eq_matrix_diff_size);
  tcase_add_test(t_case, test_eq_matrix_diff_size_2);
  tcase_add_test(t_case, test_eq_matrix_null_1);
  tcase_add_test(t_case, test_eq_matrix_null_2);
  tcase_add_test(t_case, test_eq_matrix_null_3);

  return t_case;
}