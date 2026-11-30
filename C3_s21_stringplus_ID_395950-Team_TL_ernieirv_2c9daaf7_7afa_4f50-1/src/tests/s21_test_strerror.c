#include <check.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_strerror_erc) {
  ck_assert_str_eq(s21_strerror(EINVAL), strerror(EINVAL));
  ck_assert_str_eq(s21_strerror(EACCES), strerror(EACCES));
  ck_assert_str_eq(s21_strerror(EAGAIN), strerror(EAGAIN));
}
END_TEST

START_TEST(test_strerror_negative) {
  ck_assert_str_eq(s21_strerror(-1), strerror(-1));
  ck_assert_str_eq(s21_strerror(-100), strerror(-100));
}
END_TEST

START_TEST(test_strerror_large) {
  ck_assert_str_eq(s21_strerror(99999), strerror(99999));
}
END_TEST

Suite* strerror_suite(void) {
  Suite* s;
  TCase* tc;

  s = suite_create("strerror_suite");
  tc = tcase_create("basic");

  tcase_add_test(tc, test_strerror_erc);
  tcase_add_test(tc, test_strerror_negative);
  tcase_add_test(tc, test_strerror_large);

  suite_add_tcase(s, tc);
  return s;
}
