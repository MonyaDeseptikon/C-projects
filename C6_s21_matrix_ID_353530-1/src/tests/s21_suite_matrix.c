#include "s21_tests.h"

Suite* s21_suite_matrix() {
  Suite* suite = suite_create("\n Suite - Matrix:");

  suite_add_tcase(suite, s21_t_case_create_and_remove());
  suite_add_tcase(suite, s21_t_case_eq());
  suite_add_tcase(suite, s21_t_case_sum());
  suite_add_tcase(suite, s21_t_case_sub());
  suite_add_tcase(suite, s21_t_case_mult_number());
  suite_add_tcase(suite, s21_t_case_mult_matrix());
  suite_add_tcase(suite, s21_t_case_transpose());
  suite_add_tcase(suite, s21_t_case_determinant());
  suite_add_tcase(suite, s21_t_case_calc_complements());
  suite_add_tcase(suite, s21_t_case_inverse());

  return suite;
}