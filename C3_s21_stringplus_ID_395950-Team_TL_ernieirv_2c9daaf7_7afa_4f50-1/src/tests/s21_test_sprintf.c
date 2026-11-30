#include <check.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DEFAULT_BUFFER_SIZE 248

typedef struct {
  const char* name;
  void (*test_func)();
  int buffer_size;
} TestCase;

extern int s21_sprintf(char* buffer, const char* format, ...);

START_TEST(test_simple_d) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%d", 42);
  int r2 = s21_sprintf(str2, "%d", 42);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_zero_padding_negative) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%05d", -42);
  int r2 = s21_sprintf(str2, "%05d", -42);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_plus_flag) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%+d", 42);
  int r2 = s21_sprintf(str2, "%+d", 42);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_space_flag) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "% d", 42);
  int r2 = s21_sprintf(str2, "% d", 42);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_precision) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%.5d", 42);
  int r2 = s21_sprintf(str2, "%.5d", 42);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_width_precision) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%8.5d", 42);
  int r2 = s21_sprintf(str2, "%8.5d", 42);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_left_alignment) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%-8d", 42);
  int r2 = s21_sprintf(str2, "%-8d", 42);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_precision_star) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%.*d", 5, 42);
  int r2 = s21_sprintf(str2, "%.*d", 5, 42);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_width_star_negative) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%*d", -8, 42);
  int r2 = s21_sprintf(str2, "%*d", -8, 42);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_short_d) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  short value = -123;
  int r1 = sprintf(str1, "%hd", value);
  int r2 = s21_sprintf(str2, "%hd", value);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_long_d) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  long value = -1234567890L;
  int r1 = sprintf(str1, "%ld", value);
  int r2 = s21_sprintf(str2, "%ld", value);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_long_d_large) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  long value = 9223372036854775807L;
  int r1 = sprintf(str1, "%ld", value);
  int r2 = s21_sprintf(str2, "%ld", value);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_zero_precision_zero) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%.0d", 0);
  int r2 = s21_sprintf(str2, "%.0d", 0);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_width_zero_precision_zero) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%5.0d", 0);
  int r2 = s21_sprintf(str2, "%5.0d", 0);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_minus_zero) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%-5d", 42);
  int r2 = s21_sprintf(str2, "%-5d", 42);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_negative_precision_from_star) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%.*d", -3, 42);
  int r2 = s21_sprintf(str2, "%.*d", -3, 42);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_int_max) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int value = 2147483647;
  int r1 = sprintf(str1, "%d", value);
  int r2 = s21_sprintf(str2, "%d", value);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_int_min) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int value = (-2147483647 - 1);
  int r1 = sprintf(str1, "%d", value);
  int r2 = s21_sprintf(str2, "%d", value);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_simple_i) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%i", -42);
  s21_sprintf(str2, "%i", -42);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_unsigned) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  unsigned int value = 4294967295u;
  int r1 = sprintf(str1, "%u", value);
  int r2 = s21_sprintf(str2, "%u", value);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_unsigned_width) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  unsigned int value = 12345;
  int r1 = sprintf(str1, "%10u", value);
  int r2 = s21_sprintf(str2, "%10u", value);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_unsigned_precision) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  unsigned int value = 123;
  int r1 = sprintf(str1, "%.8u", value);
  int r2 = s21_sprintf(str2, "%.8u", value);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_unsigned_zero_precision) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%.0u", 0u);
  int r2 = s21_sprintf(str2, "%.0u", 0u);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_unsigned_long_max) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  unsigned long value = ULONG_MAX;
  sprintf(str1, "%lu", value);
  s21_sprintf(str2, "%lu", value);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_unsigned_zero_padding) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%08u", 123);
  int r2 = s21_sprintf(str2, "%08u", 123);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_hash_zero_padding_octal) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%#08o", 123);
  int r2 = s21_sprintf(str2, "%#08o", 123);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_octal) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%o", 123);
  int r2 = s21_sprintf(str2, "%o", 123);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_hash_o) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%#o", 123);
  int r2 = s21_sprintf(str2, "%#o", 123);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_hash_o_zero) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%#o", 0);
  int r2 = s21_sprintf(str2, "%#o", 0);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_octal_width) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%8o", 123);
  int r2 = s21_sprintf(str2, "%8o", 123);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_hash_o_zero_precision) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%#.0o", 0);
  s21_sprintf(str2, "%#.0o", 0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_hex_lower) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%x", 255);
  int r2 = s21_sprintf(str2, "%x", 255);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_hex_upper) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%X", 255);
  int r2 = s21_sprintf(str2, "%X", 255);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_hash_x) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%#x", 255);
  int r2 = s21_sprintf(str2, "%#x", 255);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_hash_X) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%#X", 255);
  int r2 = s21_sprintf(str2, "%#X", 255);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_hash_x_zero) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%#x", 0);
  int r2 = s21_sprintf(str2, "%#x", 0);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_hash_X_zero) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%#X", 0);
  int r2 = s21_sprintf(str2, "%#X", 0);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_hash_zero_padding_hex) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%#08x", 255);
  int r2 = s21_sprintf(str2, "%#08x", 255);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_hash_width_hex) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%#8x", 255);
  int r2 = s21_sprintf(str2, "%#8x", 255);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_hex_precision) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%.6x", 255);
  int r2 = s21_sprintf(str2, "%.6x", 255);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_unsigned_long) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  unsigned long value = 4294967295ul;
  int r1 = sprintf(str1, "%lu", value);
  int r2 = s21_sprintf(str2, "%lu", value);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_unsigned_short) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  unsigned short value = 65535;
  int r1 = sprintf(str1, "%hu", value);
  int r2 = s21_sprintf(str2, "%hu", value);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_char) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%c", 'A');
  int r2 = s21_sprintf(str2, "%c", 'A');
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_char_width) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%5c", 'A');
  int r2 = s21_sprintf(str2, "%5c", 'A');
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_char_minus) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%-5c", 'A');
  int r2 = s21_sprintf(str2, "%-5c", 'A');
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_char_star_width) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%*c", 5, 'A');
  int r2 = s21_sprintf(str2, "%*c", 5, 'A');
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_string) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%s", "Hello");
  int r2 = s21_sprintf(str2, "%s", "Hello");
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_string_width) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%10s", "Hi");
  int r2 = s21_sprintf(str2, "%10s", "Hi");
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_string_minus) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%-10s", "Hi");
  int r2 = s21_sprintf(str2, "%-10s", "Hi");
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_string_precision) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%.3s", "Hello");
  int r2 = s21_sprintf(str2, "%.3s", "Hello");
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_string_width_precision) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%10.3s", "Hello");
  int r2 = s21_sprintf(str2, "%10.3s", "Hello");
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_string_zero_precision) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%.0s", "Hello");
  int r2 = s21_sprintf(str2, "%.0s", "Hello");
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_string_empty) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%s", "");
  int r2 = s21_sprintf(str2, "%s", "");
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_string_star_width) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%*s", 10, "abc");
  int r2 = s21_sprintf(str2, "%*s", 10, "abc");
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_string_star_precision) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%.*s", 3, "abcdef");
  int r2 = s21_sprintf(str2, "%.*s", 3, "abcdef");
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_string_star_width_precision) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%*.*s", 10, 4, "abcdef");
  int r2 = s21_sprintf(str2, "%*.*s", 10, 4, "abcdef");
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_string_null) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  char* ptr = NULL;
  int r1 = sprintf(str1, "%s", ptr);
  int r2 = s21_sprintf(str2, "%s", ptr);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_pointer) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int value = 42;
  int r1 = sprintf(str1, "%p", &value);
  int r2 = s21_sprintf(str2, "%p", &value);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_pointer_width) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int value = 42;
  int r1 = sprintf(str1, "%20p", &value);
  int r2 = s21_sprintf(str2, "%20p", &value);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_pointer_minus) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int value = 42;
  int r1 = sprintf(str1, "%-20p", &value);
  int r2 = s21_sprintf(str2, "%-20p", &value);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_pointer_null) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%p", NULL);
  int r2 = s21_sprintf(str2, "%p", NULL);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_simple) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%f", 3.14);
  int r2 = s21_sprintf(str2, "%f", 3.14);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_precision) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%.2f", 3.14159);
  int r2 = s21_sprintf(str2, "%.2f", 3.14159);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_negative) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "%+.2f", -3.14);
  int r2 = s21_sprintf(str2, "%+.2f", -3.14);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_round_up) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.2f", 1.999);
  s21_sprintf(str2, "%.2f", 1.999);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_zero_precision) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.0f", 3.6);
  s21_sprintf(str2, "%.0f", 3.6);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_zero_precision_zero_value) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.0f", 0.0);
  s21_sprintf(str2, "%.0f", 0.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_zero_precision_round_to_int) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.0f", 100.0);
  s21_sprintf(str2, "%.0f", 100.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_hash_zero_precision) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%#.0f", 5.0);
  s21_sprintf(str2, "%#.0f", 5.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_hash) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%#.3f", 5.0);
  s21_sprintf(str2, "%#.3f", 5.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_zero) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.2f", 0.0);
  s21_sprintf(str2, "%.2f", 0.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_long_double) {
  long double value = 3.141592653589793238L;
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%Lf", value);
  s21_sprintf(str2, "%Lf", value);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_long_double_precision) {
  long double value = 3.141592653589793238L;
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.10Lf", value);
  s21_sprintf(str2, "%.10Lf", value);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_negative_zero) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  double value = -0.0;
  sprintf(str1, "%f", value);
  s21_sprintf(str2, "%f", value);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_negative_zero_precision) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  double value = -0.0;
  sprintf(str1, "%.2f", value);
  s21_sprintf(str2, "%.2f", value);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_width) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%10.2f", 3.14);
  s21_sprintf(str2, "%10.2f", 3.14);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_minus_width) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%-10.2f", 3.14);
  s21_sprintf(str2, "%-10.2f", 3.14);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_star) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%*.*f", 10, 3, 3.14159);
  s21_sprintf(str2, "%*.*f", 10, 3, 3.14159);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_negative_zero_plus_float) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%+f", -0.0);
  s21_sprintf(str2, "%+f", -0.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_negative_zero_plus) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%+f", -0.0);
  s21_sprintf(str2, "%+f", -0.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_1) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.0f", 9.5);
  s21_sprintf(str2, "%.0f", 9.5);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_2) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.0f", 9.4);
  s21_sprintf(str2, "%.0f", 9.4);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_3) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.2f", 1.005);
  s21_sprintf(str2, "%.2f", 1.005);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_nan) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  double value = NAN;
  sprintf(str1, "%f", value);
  s21_sprintf(str2, "%f", value);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_inf) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  double value = INFINITY;
  sprintf(str1, "%f", value);
  s21_sprintf(str2, "%f", value);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_round_carry) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.2f", 9.999);
  s21_sprintf(str2, "%.2f", 9.999);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_round_carry_integer) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.2f", 99.999);
  s21_sprintf(str2, "%.2f", 99.999);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_negative_inf) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  double value = -INFINITY;
  sprintf(str1, "%f", value);
  s21_sprintf(str2, "%f", value);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_plus_inf) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%+f", INFINITY);
  s21_sprintf(str2, "%+f", INFINITY);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_nan_width) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%10f", NAN);
  s21_sprintf(str2, "%10f", NAN);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_float_nan_zero_padding) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%010f", NAN);
  s21_sprintf(str2, "%010f", NAN);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_scientific_basic) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%e", 12345.0);
  s21_sprintf(str2, "%e", 12345.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_scientific_negative) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%e", -0.00123);
  s21_sprintf(str2, "%e", -0.00123);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_scientific_precision) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.3e", 123.456);
  s21_sprintf(str2, "%.3e", 123.456);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_negative_zero_scien) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%e", -0.0);
  s21_sprintf(str2, "%e", -0.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_scientific_round_up) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.2e", 9.999);
  s21_sprintf(str2, "%.2e", 9.999);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_scientific_round_exponent_upper) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.2E", 9.999);
  s21_sprintf(str2, "%.2E", 9.999);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_general_basic) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%g", 123.45);
  s21_sprintf(str2, "%g", 123.45);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_general_remove_zero) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.6g", 12.34000);
  s21_sprintf(str2, "%.6g", 12.34000);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_general_scientific) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%g", 123456789.0);
  s21_sprintf(str2, "%g", 123456789.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_general_hash) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%#g", 12.0);
  s21_sprintf(str2, "%#g", 12.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_general_upper) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.6G", 12345678.0);
  s21_sprintf(str2, "%.6G", 12345678.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_general_upper_small) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.6G", 0.000123456);
  s21_sprintf(str2, "%.6G", 0.000123456);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_general_upper_hash) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%#G", 12.0);
  s21_sprintf(str2, "%#G", 12.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_general_upper_minus) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.4G", -123456.0);
  s21_sprintf(str2, "%.4G", -123456.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_general_1) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%G", 0.0);
  s21_sprintf(str2, "%G", 0.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_general_2) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%G", 1.0);
  s21_sprintf(str2, "%G", 1.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_general_3) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.1G", 99999.0);
  s21_sprintf(str2, "%.1G", 99999.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_general_4) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.5G", 0.000012345);
  s21_sprintf(str2, "%.5G", 0.000012345);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_general_5) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%10G", 123.0);
  s21_sprintf(str2, "%10G", 123.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_general_6) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%-10G", 123.0);
  s21_sprintf(str2, "%-10G", 123.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_general_7) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.1G", 999999.0);
  s21_sprintf(str2, "%.1G", 999999.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_general_8) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.2G", 99999.0);
  s21_sprintf(str2, "%.2G", 99999.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_general_zero) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.3g", 0.0);
  s21_sprintf(str2, "%.3g", 0.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_negative_zero_gen) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%g", -0.0);
  s21_sprintf(str2, "%g", -0.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_gen_hash) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%#g", 12.0);
  s21_sprintf(str2, "%#g", 12.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_gen_round) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "%.2G", 999.0);
  s21_sprintf(str2, "%.2G", 999.0);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_n_basic) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int n1 = 0;
  int n2 = 0;
  sprintf(str1, "Hello%n World", &n1);
  s21_sprintf(str2, "Hello%n World", &n2);
  ck_assert_str_eq(str1, str2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(test_n_after_number) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int n1 = 0;
  int n2 = 0;
  sprintf(str1, "%d%n", 12345, &n1);
  s21_sprintf(str2, "%d%n", 12345, &n2);
  ck_assert_str_eq(str1, str2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(test_n_start) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int n1 = 0;
  int n2 = 0;
  sprintf(str1, "%nHello", &n1);
  s21_sprintf(str2, "%nHello", &n2);
  ck_assert_str_eq(str1, str2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(test_n_int) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int n1 = 0;
  int n2 = 0;
  sprintf(str1, "abc%ndef", &n1);
  s21_sprintf(str2, "abc%ndef", &n2);
  ck_assert_str_eq(str1, str2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(test_n_short) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  short n1 = 0;
  short n2 = 0;
  sprintf(str1, "abcdef%hn", &n1);
  s21_sprintf(str2, "abcdef%hn", &n2);
  ck_assert_str_eq(str1, str2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(test_n_long) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  long n1 = 0;
  long n2 = 0;
  sprintf(str1, "abcdefghi%ln", &n1);
  s21_sprintf(str2, "abcdefghi%ln", &n2);
  ck_assert_str_eq(str1, str2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(test_n_after_width) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int n1 = 0;
  int n2 = 0;
  sprintf(str1, "%10d%n", 42, &n1);
  s21_sprintf(str2, "%10d%n", 42, &n2);
  ck_assert_str_eq(str1, str2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(test_percent) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  int r1 = sprintf(str1, "100%%");
  int r2 = s21_sprintf(str2, "100%%");
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(str1, str2);
}
END_TEST

START_TEST(test_mixed_specifiers) {
  char str1[DEFAULT_BUFFER_SIZE];
  char str2[DEFAULT_BUFFER_SIZE];
  sprintf(str1, "Int: %d, Str: %s, Char: %c, Float: %.2f!", 42, "hello", 'A',
          3.14);
  s21_sprintf(str2, "Int: %d, Str: %s, Char: %c, Float: %.2f!", 42, "hello",
              'A', 3.14);
  ck_assert_str_eq(str1, str2);
}
END_TEST

Suite* sprintf_suite(void) {
  Suite* suite;

  TCase* tc_int;
  TCase* tc_unsigned;
  TCase* tc_char;
  TCase* tc_string;
  TCase* tc_pointer;
  TCase* tc_float;
  TCase* tc_scien;
  TCase* tc_gen;
  TCase* tc_n;
  TCase* tc_other;

  suite = suite_create("s21_sprintf");

  tc_int = tcase_create("integer");
  tcase_add_test(tc_int, test_simple_d);
  tcase_add_test(tc_int, test_zero_padding_negative);
  tcase_add_test(tc_int, test_plus_flag);
  tcase_add_test(tc_int, test_space_flag);
  tcase_add_test(tc_int, test_precision);
  tcase_add_test(tc_int, test_width_precision);
  tcase_add_test(tc_int, test_left_alignment);
  tcase_add_test(tc_int, test_precision_star);
  tcase_add_test(tc_int, test_width_star_negative);
  tcase_add_test(tc_int, test_short_d);
  tcase_add_test(tc_int, test_long_d);
  tcase_add_test(tc_int, test_zero_precision_zero);
  tcase_add_test(tc_int, test_width_zero_precision_zero);
  tcase_add_test(tc_int, test_minus_zero);
  tcase_add_test(tc_int, test_negative_precision_from_star);
  tcase_add_test(tc_int, test_int_max);
  tcase_add_test(tc_int, test_int_min);
  tcase_add_test(tc_int, test_long_d_large);
  tcase_add_test(tc_int, test_simple_i);
  suite_add_tcase(suite, tc_int);

  tc_unsigned = tcase_create("unsigned");
  tcase_add_test(tc_unsigned, test_unsigned);
  tcase_add_test(tc_unsigned, test_unsigned_width);
  tcase_add_test(tc_unsigned, test_unsigned_precision);
  tcase_add_test(tc_unsigned, test_unsigned_zero_precision);
  tcase_add_test(tc_unsigned, test_octal);
  tcase_add_test(tc_unsigned, test_hash_o);
  tcase_add_test(tc_unsigned, test_hash_o_zero);
  tcase_add_test(tc_unsigned, test_octal_width);
  tcase_add_test(tc_unsigned, test_hex_lower);
  tcase_add_test(tc_unsigned, test_hex_upper);
  tcase_add_test(tc_unsigned, test_hash_x);
  tcase_add_test(tc_unsigned, test_hash_X);
  tcase_add_test(tc_unsigned, test_hash_x_zero);
  tcase_add_test(tc_unsigned, test_hash_X_zero);
  tcase_add_test(tc_unsigned, test_hash_zero_padding_hex);
  tcase_add_test(tc_unsigned, test_hash_width_hex);
  tcase_add_test(tc_unsigned, test_hex_precision);
  tcase_add_test(tc_unsigned, test_unsigned_long);
  tcase_add_test(tc_unsigned, test_unsigned_short);
  tcase_add_test(tc_unsigned, test_unsigned_long_max);
  tcase_add_test(tc_unsigned, test_hash_o_zero_precision);
  tcase_add_test(tc_unsigned, test_unsigned_zero_padding);
  tcase_add_test(tc_unsigned, test_hash_zero_padding_octal);
  suite_add_tcase(suite, tc_unsigned);

  tc_char = tcase_create("char");
  tcase_add_test(tc_char, test_char);
  tcase_add_test(tc_char, test_char_width);
  tcase_add_test(tc_char, test_char_minus);
  tcase_add_test(tc_char, test_char_star_width);
  suite_add_tcase(suite, tc_char);

  tc_string = tcase_create("string");
  tcase_add_test(tc_string, test_string);
  tcase_add_test(tc_string, test_string_width);
  tcase_add_test(tc_string, test_string_minus);
  tcase_add_test(tc_string, test_string_precision);
  tcase_add_test(tc_string, test_string_width_precision);
  tcase_add_test(tc_string, test_string_zero_precision);
  tcase_add_test(tc_string, test_string_empty);
  tcase_add_test(tc_string, test_string_star_width);
  tcase_add_test(tc_string, test_string_star_precision);
  tcase_add_test(tc_string, test_string_star_width_precision);
  tcase_add_test(tc_string, test_string_null);
  suite_add_tcase(suite, tc_string);

  tc_pointer = tcase_create("pointer");
  tcase_add_test(tc_pointer, test_pointer);
  tcase_add_test(tc_pointer, test_pointer_width);
  tcase_add_test(tc_pointer, test_pointer_minus);
  tcase_add_test(tc_pointer, test_pointer_null);
  suite_add_tcase(suite, tc_pointer);

  tc_float = tcase_create("float");
  tcase_add_test(tc_float, test_float_simple);
  tcase_add_test(tc_float, test_float_precision);
  tcase_add_test(tc_float, test_float_negative);
  tcase_add_test(tc_float, test_float_round_up);
  tcase_add_test(tc_float, test_float_zero_precision);
  tcase_add_test(tc_float, test_float_zero_precision_zero_value);
  tcase_add_test(tc_float, test_float_zero_precision_round_to_int);
  tcase_add_test(tc_float, test_float_hash_zero_precision);
  tcase_add_test(tc_float, test_float_hash);
  tcase_add_test(tc_float, test_long_double);
  tcase_add_test(tc_float, test_long_double_precision);
  tcase_add_test(tc_float, test_float_zero);
  tcase_add_test(tc_float, test_negative_zero);
  tcase_add_test(tc_float, test_float_width);
  tcase_add_test(tc_float, test_float_minus_width);
  tcase_add_test(tc_float, test_float_star);
  tcase_add_test(tc_float, test_negative_zero_precision);
  tcase_add_test(tc_float, test_negative_zero_plus_float);
  tcase_add_test(tc_float, test_negative_zero_plus);
  tcase_add_test(tc_float, test_1);
  tcase_add_test(tc_float, test_2);
  tcase_add_test(tc_float, test_3);
  tcase_add_test(tc_float, test_float_nan);
  tcase_add_test(tc_float, test_float_inf);
  tcase_add_test(tc_float, test_float_round_carry);
  tcase_add_test(tc_float, test_float_round_carry_integer);
  tcase_add_test(tc_float, test_float_negative_inf);
  tcase_add_test(tc_float, test_float_plus_inf);
  tcase_add_test(tc_float, test_float_nan_width);
  tcase_add_test(tc_float, test_float_nan_zero_padding);
  suite_add_tcase(suite, tc_float);

  tc_scien = tcase_create("scien");
  tcase_add_test(tc_scien, test_scientific_basic);
  tcase_add_test(tc_scien, test_scientific_negative);
  tcase_add_test(tc_scien, test_scientific_precision);
  tcase_add_test(tc_scien, test_general_basic);
  tcase_add_test(tc_scien, test_general_remove_zero);
  tcase_add_test(tc_scien, test_general_scientific);
  tcase_add_test(tc_scien, test_general_hash);
  tcase_add_test(tc_scien, test_negative_zero_scien);
  tcase_add_test(tc_scien, test_scientific_round_up);
  tcase_add_test(tc_scien, test_scientific_round_exponent_upper);
  suite_add_tcase(suite, tc_scien);

  tc_gen = tcase_create("gen");
  tcase_add_test(tc_gen, test_general_upper);
  tcase_add_test(tc_gen, test_general_upper_small);
  tcase_add_test(tc_gen, test_general_upper_hash);
  tcase_add_test(tc_gen, test_general_upper_minus);
  tcase_add_test(tc_gen, test_general_1);
  tcase_add_test(tc_gen, test_general_2);
  tcase_add_test(tc_gen, test_general_3);
  tcase_add_test(tc_gen, test_general_4);
  tcase_add_test(tc_gen, test_general_5);
  tcase_add_test(tc_gen, test_general_6);
  tcase_add_test(tc_gen, test_general_7);
  tcase_add_test(tc_gen, test_general_8);
  tcase_add_test(tc_gen, test_general_zero);
  tcase_add_test(tc_gen, test_negative_zero_gen);
  tcase_add_test(tc_gen, test_gen_hash);
  tcase_add_test(tc_gen, test_gen_round);
  suite_add_tcase(suite, tc_gen);

  tc_n = tcase_create("n");
  tcase_add_test(tc_n, test_n_basic);
  tcase_add_test(tc_n, test_n_after_number);
  tcase_add_test(tc_n, test_n_start);
  tcase_add_test(tc_n, test_n_int);
  tcase_add_test(tc_n, test_n_short);
  tcase_add_test(tc_n, test_n_long);
  tcase_add_test(tc_n, test_n_after_width);
  suite_add_tcase(suite, tc_n);

  tc_other = tcase_create("other");
  tcase_add_test(tc_other, test_percent);
  tcase_add_test(tc_other, test_mixed_specifiers);
  suite_add_tcase(suite, tc_other);

  return suite;
}
