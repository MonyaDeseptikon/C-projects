#include "s21_test_string_part5.h"

#include <check.h>
#include <stddef.h>
#include <stdlib.h>

static void check_result(void* result, const char* expected) {
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq((char*)result, expected);
  free(result);
}

static void check_null(void* result) {
  ck_assert_ptr_null(result);
  free(result);
}

START_TEST(to_upper_case) {
  check_result(s21_to_upper("Hello world"), "HELLO WORLD");
  check_result(s21_to_upper("_HelLO world!!!"), "_HELLO WORLD!!!");
  check_result(s21_to_upper("_HelLO world!!!\n"), "_HELLO WORLD!!!\n");
  check_result(s21_to_upper("123456HELLO"), "123456HELLO");
  check_result(s21_to_upper(" "), " ");
  check_result(s21_to_upper(""), "");
  check_result(s21_to_upper("@#$%^&*()_+12345"), "@#$%^&*()_+12345");
  check_result(s21_to_upper("{}|~"), "{}|~");
  check_result(s21_to_upper("z"), "Z");
  check_null(s21_to_upper(S21_NULL));
}
END_TEST

START_TEST(to_lower_case) {
  check_result(s21_to_lower("Hello world"), "hello world");
  check_result(s21_to_lower("_HelLO world!!!"), "_hello world!!!");
  check_result(s21_to_lower("_HelLO world!!!\n"), "_hello world!!!\n");
  check_result(s21_to_lower("123456hello"), "123456hello");
  check_result(s21_to_lower(" "), " ");
  check_result(s21_to_lower(""), "");
  check_result(s21_to_lower("!@#$%^&*()_+12345"), "!@#$%^&*()_+12345");
  check_null(s21_to_lower(S21_NULL));
  check_result(s21_to_lower("ABCXYZ"), "abcxyz");
  check_result(s21_to_lower("HELLO["), "hello[");
}
END_TEST

START_TEST(insert_string) {
  check_result(s21_insert("Hello world", "My ", 6), "Hello My world");
  check_result(s21_insert("Hello world", "My ", 11), "Hello worldMy ");
  check_result(s21_insert("Hello world", "My ", 0), "My Hello world");
  check_null(s21_insert(S21_NULL, "My ", 11));
  check_null(s21_insert("Hello world", "My ", 20));
  check_result(s21_insert("Hello world", S21_NULL, 6), "Hello world");
  check_result(s21_insert("Hello", "", 3), "Hello");
  check_result(s21_insert("World", "", 0), "World");
  check_null(s21_insert(S21_NULL, "Test", 0));
  check_result(s21_insert("", "Data", 0), "Data");
  check_null(s21_insert("", "Data", 1));
  check_result(s21_insert("A", "B", 0), "BA");
  check_result(s21_insert("!!!", "?@", 1), "!?@!!");
  check_result(s21_insert("123", "0", 0), "0123");
}
END_TEST

START_TEST(trim_string) {
  check_result(s21_trim("  Hello world", " "), "Hello world");
  check_result(s21_trim("  Hello world   ", " "), "Hello world");
  check_result(s21_trim("!  Hello world!  !", " !"), "Hello world");
  check_result(s21_trim("!  Hello world!  !", "! "), "Hello world");
  check_result(s21_trim("!  Hello world!  !", ""), "!  Hello world!  !");
  check_null(s21_trim(S21_NULL, " "));
  check_result(s21_trim("Hello world", S21_NULL), "Hello world");
  check_result(s21_trim("                  ", " !"), "");
  check_result(s21_trim("!!!!!", "!"), "");
  check_result(s21_trim("", " "), "");
  check_result(s21_trim(" ", " \t"), "");
  check_result(s21_trim("\t\tHello\t", "\t"), "Hello");
  check_result(s21_trim("\n\nTest\n", "\n"), "Test");
  check_result(s21_trim("x", " !"), "x");
  check_result(s21_trim("  Test  ", " a"), "Test");
}
END_TEST

Suite* special_suite(void) {
  Suite* suite = suite_create("s21_string_part5");

  TCase* tc_tu = tcase_create("to_upper");
  tcase_add_test(tc_tu, to_upper_case);
  suite_add_tcase(suite, tc_tu);

  TCase* tc_tl = tcase_create("to_lower");
  tcase_add_test(tc_tl, to_lower_case);
  suite_add_tcase(suite, tc_tl);

  TCase* tc_ins = tcase_create("insert");
  tcase_add_test(tc_ins, insert_string);
  suite_add_tcase(suite, tc_ins);

  TCase* tc_trim = tcase_create("trim");
  tcase_add_test(tc_trim, trim_string);
  suite_add_tcase(suite, tc_trim);

  return suite;
}