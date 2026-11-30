#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_strlen_empty) {
  ck_assert_uint_eq(s21_strlen(""), 0);
  ck_assert_uint_eq(strlen(""), 0);
}
END_TEST

START_TEST(test_strlen_basic) {
  ck_assert_uint_eq(s21_strlen("hello"), 5);
  ck_assert_uint_eq(strlen("hello"), 5);
}
END_TEST

START_TEST(test_strlen_space) {
  ck_assert_uint_eq(s21_strlen(" "), 1);
  ck_assert_uint_eq(s21_strlen("   "), 3);
  ck_assert_uint_eq(strlen("   "), 3);
}
END_TEST

START_TEST(test_strlen_special) {
  ck_assert_uint_eq(s21_strlen("!@#$%^&*()"), 10);
  ck_assert_uint_eq(strlen("!@#$%^&*()"), 10);
}
END_TEST

START_TEST(test_strlen_long) {
  char str[100];
  memset(str, 'a', 99);
  str[99] = '\0';
  ck_assert_uint_eq(s21_strlen(str), 99);
  ck_assert_uint_eq(strlen(str), 99);
}
END_TEST

START_TEST(test_strlen_with_null) {
  char str[] = "abc\0def";
  ck_assert_uint_eq(s21_strlen(str), 3);
  ck_assert_uint_eq(strlen(str), 3);
}
END_TEST

Suite* strlen_suite(void) {
  Suite* s;
  TCase* tc;

  s = suite_create("strlen_suite");
  tc = tcase_create("basic");

  tcase_add_test(tc, test_strlen_empty);
  tcase_add_test(tc, test_strlen_basic);
  tcase_add_test(tc, test_strlen_space);
  tcase_add_test(tc, test_strlen_special);
  tcase_add_test(tc, test_strlen_long);
  tcase_add_test(tc, test_strlen_with_null);

  suite_add_tcase(s, tc);
  return s;
}
