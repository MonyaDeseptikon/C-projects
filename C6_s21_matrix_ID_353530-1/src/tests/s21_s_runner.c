#include "s21_tests.h"

int main(void) {
  SRunner* s21_s_runner = srunner_create(s21_suite_matrix());

  srunner_run_all(s21_s_runner, CK_NORMAL);
  int failed = srunner_ntests_failed(s21_s_runner);
  srunner_free(s21_s_runner);

  return (failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}