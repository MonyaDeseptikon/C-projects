#include "s21_test_sscanf.h"

#include <math.h>
#include <stdio.h>

#include "../s21_string.h"

START_TEST(s21_sscanf_signed_integer_test) {
  int decimal = 0;
  int octal_auto = 0;
  int hex_auto = 0;
  int expected_decimal = 0;
  int expected_octal_auto = 0;
  int expected_hex_auto = 0;
  int count = -1;
  int expected_count = -1;
  const char* input = " -42 077 0x2a tail";
  const char* format = "%d %i %i %n";

  int result =
      s21_sscanf(input, format, &decimal, &octal_auto, &hex_auto, &count);
  int expected = sscanf(input, format, &expected_decimal, &expected_octal_auto,
                        &expected_hex_auto, &expected_count);

  ck_assert_int_eq(result, expected);
  ck_assert_int_eq(decimal, expected_decimal);
  ck_assert_int_eq(octal_auto, expected_octal_auto);
  ck_assert_int_eq(hex_auto, expected_hex_auto);
  ck_assert_int_eq(count, expected_count);
}
END_TEST

START_TEST(s21_sscanf_unsigned_and_lengths_test) {
  unsigned int decimal = 0;
  unsigned int octal = 0;
  unsigned int hex_lower = 0;
  unsigned int hex_upper = 0;
  unsigned int expected_decimal = 0;
  unsigned int expected_octal = 0;
  unsigned int expected_hex_lower = 0;
  unsigned int expected_hex_upper = 0;
  short short_value = 0;
  short expected_short = 0;
  unsigned long long_value = 0;
  unsigned long expected_long = 0;
  const char* input = "-1 755 ff FF -123 400000";
  const char* format = "%u %o %x %X %hd %lu";

  int result = s21_sscanf(input, format, &decimal, &octal, &hex_lower,
                          &hex_upper, &short_value, &long_value);
  int expected = sscanf(input, format, &expected_decimal, &expected_octal,
                        &expected_hex_lower, &expected_hex_upper,
                        &expected_short, &expected_long);

  ck_assert_int_eq(result, expected);
  ck_assert_uint_eq(decimal, expected_decimal);
  ck_assert_uint_eq(octal, expected_octal);
  ck_assert_uint_eq(hex_lower, expected_hex_lower);
  ck_assert_uint_eq(hex_upper, expected_hex_upper);
  ck_assert_int_eq(short_value, expected_short);
  ck_assert_uint_eq(long_value, expected_long);
}
END_TEST

START_TEST(s21_sscanf_float_specifiers_test) {
  float f = 0.0F;
  float e = 0.0F;
  float upper_e = 0.0F;
  float g = 0.0F;
  float upper_g = 0.0F;
  float expected_f = 0.0F;
  float expected_e = 0.0F;
  float expected_upper_e = 0.0F;
  float expected_g = 0.0F;
  float expected_upper_g = 0.0F;
  const char* input = "-12.5 .25e2 6.125E-2 0.1 -7e+4";
  const char* format = "%f %e %E %g %G";

  int result = s21_sscanf(input, format, &f, &e, &upper_e, &g, &upper_g);
  int expected = sscanf(input, format, &expected_f, &expected_e,
                        &expected_upper_e, &expected_g, &expected_upper_g);

  ck_assert_int_eq(result, expected);
  ck_assert_float_eq(f, expected_f);
  ck_assert_float_eq(e, expected_e);
  ck_assert_float_eq(upper_e, expected_upper_e);
  ck_assert_float_eq(g, expected_g);
  ck_assert_float_eq(upper_g, expected_upper_g);
}
END_TEST

START_TEST(s21_sscanf_float_lengths_and_special_values_test) {
  double double_value = 0.0;
  double expected_double = 0.0;
  long double long_double = 0.0L;
  long double expected_long_double = 0.0L;
  float infinity = 0.0F;
  float expected_infinity = 0.0F;
  float not_a_number = 0.0F;
  float expected_not_a_number = 0.0F;
  const char* input = "1.234567890123 6.125E-20 -infinity nan";
  const char* format = "%lf %Lf %f %f";

  int result = s21_sscanf(input, format, &double_value, &long_double, &infinity,
                          &not_a_number);
  int expected = sscanf(input, format, &expected_double, &expected_long_double,
                        &expected_infinity, &expected_not_a_number);

  ck_assert_int_eq(result, expected);
  ck_assert_double_eq(double_value, expected_double);
  ck_assert(fabsl(long_double - expected_long_double) < 1e-24L);
  ck_assert_int_eq(isinf(infinity), isinf(expected_infinity));
  ck_assert_int_eq(signbit(infinity), signbit(expected_infinity));
  ck_assert_int_eq(isnan(not_a_number), isnan(expected_not_a_number));
}
END_TEST

START_TEST(s21_sscanf_string_char_width_and_suppression_test) {
  char word[8] = {0};
  char expected_word[8] = {0};
  char characters[4] = {0};
  char expected_characters[4] = {0};
  int number = 0;
  int expected_number = 0;
  int count = -1;
  int expected_count = -1;
  const char* input = "abcdef XYZ 12345";
  const char* format = "%3s%*3s %3c %3d%n";

  int result = s21_sscanf(input, format, word, characters, &number, &count);
  int expected = sscanf(input, format, expected_word, expected_characters,
                        &expected_number, &expected_count);

  ck_assert_int_eq(result, expected);
  ck_assert_str_eq(word, expected_word);
  ck_assert_int_eq(characters[0], expected_characters[0]);
  ck_assert_int_eq(characters[1], expected_characters[1]);
  ck_assert_int_eq(characters[2], expected_characters[2]);
  ck_assert_int_eq(number, expected_number);
  ck_assert_int_eq(count, expected_count);
}
END_TEST

START_TEST(s21_sscanf_pointer_literal_and_percent_test) {
  void* pointer = S21_NULL;
  void* expected_pointer = S21_NULL;
  int number = 0;
  int expected_number = 0;
  const char* input = "address=0x123abc rate=100%";
  const char* format = "address=%p rate=%d%%";

  int result = s21_sscanf(input, format, &pointer, &number);
  int expected = sscanf(input, format, &expected_pointer, &expected_number);

  ck_assert_int_eq(result, expected);
  ck_assert_ptr_eq(pointer, expected_pointer);
  ck_assert_int_eq(number, expected_number);
}
END_TEST

START_TEST(s21_sscanf_failure_results_test) {
  int value = 77;
  int expected_value = 77;

  int input_failure = s21_sscanf("", "%d", &value);
  int expected_input_failure = sscanf("", "%d", &expected_value);
  ck_assert_int_eq(input_failure, expected_input_failure);
  ck_assert_int_eq(value, expected_value);

  int match_failure = s21_sscanf("abc", "%d", &value);
  int expected_match_failure = sscanf("abc", "%d", &expected_value);
  ck_assert_int_eq(match_failure, expected_match_failure);
  ck_assert_int_eq(value, expected_value);

  int partial_result = s21_sscanf("42", "%d %d", &value, &value);
  int expected_partial_result =
      sscanf("42", "%d %d", &expected_value, &expected_value);
  ck_assert_int_eq(partial_result, expected_partial_result);
}
END_TEST

START_TEST(s21_sscanf_partial_character_field_test) {
  char characters[4] = {'?', '?', '?', '\0'};
  char expected_characters[4] = {'?', '?', '?', '\0'};
  int count = -1;
  int expected_count = -1;

  int result = s21_sscanf("abcd", "%3c%n", characters, &count);
  int expected = sscanf("abcd", "%3c%n", expected_characters, &expected_count);

  ck_assert_int_eq(result, expected);
  ck_assert_int_eq(characters[0], expected_characters[0]);
  ck_assert_int_eq(characters[1], expected_characters[1]);
  ck_assert_int_eq(characters[2], expected_characters[2]);
  ck_assert_int_eq(count, expected_count);
}
END_TEST

START_TEST(s21_sscanf_empty_input_test) {
  char c1 = '?', c2 = '?';
  int r1 = s21_sscanf("", "%c", &c1);
  int r2 = sscanf("", "%c", &c2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(s21_sscanf_edge_cases) {
  int a1 = 0;
  int a2 = 0;
  int b1 = 0;
  int b2 = 0;

  double d1 = 0.0;
  double d2 = 0.0;

  unsigned int u1 = 0;
  unsigned int u2 = 0;

  char s1[64] = {0};
  char s2[64] = {0};

  char c1 = '\0';
  char c2 = '\0';
  char c3 = '\0';
  char c4 = '\0';

  ck_assert_int_eq(s21_sscanf("0x1F", "%x", &u1), sscanf("0x1F", "%x", &u2));
  ck_assert_uint_eq(u1, u2);

  ck_assert_int_eq(s21_sscanf("ff", "%x", &u1), sscanf("ff", "%x", &u2));
  ck_assert_uint_eq(u1, u2);

  ck_assert_int_eq(s21_sscanf("zz", "%x", &u1), sscanf("zz", "%x", &u2));

  ck_assert_int_eq(s21_sscanf("-42", "%d", &a1), sscanf("-42", "%d", &a2));
  ck_assert_int_eq(a1, a2);

  ck_assert_int_eq(s21_sscanf("+42", "%d", &a1), sscanf("+42", "%d", &a2));
  ck_assert_int_eq(a1, a2);

  ck_assert_int_eq(s21_sscanf("0.5", "%lf", &d1), sscanf("0.5", "%lf", &d2));
  ck_assert_double_eq(d1, d2);

  ck_assert_int_eq(s21_sscanf("1e5", "%lf", &d1), sscanf("1e5", "%lf", &d2));
  ck_assert_double_eq(d1, d2);

  ck_assert_int_eq(s21_sscanf("", "%d", &a1), sscanf("", "%d", &a2));

  ck_assert_int_eq(s21_sscanf("abc", "%d", &a1), sscanf("abc", "%d", &a2));

  ck_assert_int_eq(s21_sscanf("42", "%d %d", &a1, &b1),
                   sscanf("42", "%d %d", &a2, &b2));

  ck_assert_int_eq(s21_sscanf("   ", "%s", s1), sscanf("   ", "%s", s2));

  ck_assert_int_eq(s21_sscanf("42abc", "%d%s", &a1, s1),
                   sscanf("42abc", "%d%s", &a2, s2));
  ck_assert_int_eq(a1, a2);
  ck_assert_str_eq(s1, s2);

  ck_assert_int_eq(s21_sscanf("12345", "%2d%3d", &a1, &b1),
                   sscanf("12345", "%2d%3d", &a2, &b2));
  ck_assert_int_eq(a1, a2);
  ck_assert_int_eq(b1, b2);

  ck_assert_int_eq(s21_sscanf("a b", "%c %c", &c1, &c3),
                   sscanf("a b", "%c %c", &c2, &c4));
  ck_assert_int_eq(c1, c2);
  ck_assert_int_eq(c3, c4);

  a1 = 123;
  (void)s21_sscanf("-", "%d", &a1);

  a1 = 123;
  (void)s21_sscanf("+", "%d", &a1);

  d1 = 123.0;
  (void)s21_sscanf(".", "%lf", &d1);

  d1 = 123.0;
  (void)s21_sscanf("1e", "%lf", &d1);

  u1 = 123;
  (void)s21_sscanf("0x", "%x", &u1);
}
END_TEST

Suite* s21_sscanf_suite(void) {
  Suite* suite = suite_create("s21_sscanf");
  TCase* core = tcase_create("core");

  tcase_add_test(core, s21_sscanf_signed_integer_test);
  tcase_add_test(core, s21_sscanf_unsigned_and_lengths_test);
  tcase_add_test(core, s21_sscanf_float_specifiers_test);
  tcase_add_test(core, s21_sscanf_float_lengths_and_special_values_test);
  tcase_add_test(core, s21_sscanf_string_char_width_and_suppression_test);
  tcase_add_test(core, s21_sscanf_pointer_literal_and_percent_test);
  tcase_add_test(core, s21_sscanf_failure_results_test);
  tcase_add_test(core, s21_sscanf_partial_character_field_test);
  tcase_add_test(core, s21_sscanf_empty_input_test);
  tcase_add_test(core, s21_sscanf_edge_cases);
  suite_add_tcase(suite, core);

  return suite;
}