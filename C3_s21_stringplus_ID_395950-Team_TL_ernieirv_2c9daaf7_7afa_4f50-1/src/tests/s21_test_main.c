#include <stdlib.h>

#include "s21_test_sscanf.h"
#include "s21_test_string.h"
#include "s21_test_string_part5.h"

int main(void) {
  int failed = 0;
  SRunner* runner = srunner_create(string_suite());
  srunner_add_suite(runner, special_suite());
  srunner_add_suite(runner, sprintf_suite());
  srunner_add_suite(runner, strerror_suite());
  srunner_add_suite(runner, strlen_suite());
  srunner_add_suite(runner, s21_sscanf_suite());
  srunner_set_fork_status(runner, CK_NOFORK);
  srunner_run_all(runner, CK_NORMAL);
  failed = srunner_ntests_failed(runner);
  srunner_free(runner);

  return failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
