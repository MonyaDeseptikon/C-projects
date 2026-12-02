#include <check.h>
#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

#include "../s21_decimal.h"
#include "../s21_decimal_internal.h"

typedef int (*s21_binary_operation)(s21_decimal, s21_decimal, s21_decimal*);
typedef int (*s21_unary_operation)(s21_decimal, s21_decimal*);

static s21_decimal s21_test_decimal(const char* text) {
  s21_decimal result = {{0}};
  uint32_t words[3] = {0};
  int negative = 0;
  int fractional = 0;
  int scale = 0;

  if (*text == '-') {
    negative = 1;
    ++text;
  } else if (*text == '+') {
    ++text;
  }

  while (*text != '\0') {
    if (*text == '.') {
      ck_assert_int_eq(fractional, 0);
      fractional = 1;
    } else {
      ck_assert(*text >= '0' && *text <= '9');

      uint64_t carry = (uint32_t)(*text - '0');

      for (int i = 0; i < 3; ++i) {
        uint64_t current = (uint64_t)words[i] * 10 + carry;

        words[i] = (uint32_t)current;
        carry = current >> 32;
      }

      ck_assert_uint_eq(carry, 0);

      if (fractional) {
        ++scale;
      }
    }

    ++text;
  }

  ck_assert_int_le(scale, 28);

  for (int i = 0; i < 3; ++i) {
    result.bits[i] = (int)words[i];
  }

  uint32_t control = (uint32_t)scale << 16;

  if (negative) {
    control |= UINT32_C(0x80000000);
  }

  result.bits[3] = (int)control;

  return result;
}

static void s21_test_expect(s21_decimal actual, const char* expected) {
  s21_decimal reference = s21_test_decimal(expected);
  uint32_t control = (uint32_t)actual.bits[3];

  ck_assert_uint_eq(control & UINT32_C(0x7F00FFFF), 0);
  ck_assert_uint_le((control >> 16) & UINT32_C(0xFF), 28);

  ck_assert_msg(s21_is_equal(actual, reference),
                "Expected %s; actual bits = %08x %08x %08x %08x", expected,
                (unsigned int)actual.bits[0], (unsigned int)actual.bits[1],
                (unsigned int)actual.bits[2], (unsigned int)actual.bits[3]);
}

static void s21_test_binary(s21_binary_operation operation, const char* left,
                            const char* right, const char* expected) {
  s21_decimal result = {{0}};

  ck_assert_int_eq(
      operation(s21_test_decimal(left), s21_test_decimal(right), &result), 0);

  s21_test_expect(result, expected);
}

static void s21_test_unary(s21_unary_operation operation, const char* source,
                           const char* expected) {
  s21_decimal result = {{0}};
  ck_assert_int_eq(operation(s21_test_decimal(source), &result), 0);
  s21_test_expect(result, expected);
}

START_TEST(s21_test_add_sub) {
  s21_test_binary(s21_add, "1.25", "2.75", "4");
  s21_test_binary(s21_add, "0.1", "0.2", "0.3");
  s21_test_binary(s21_add, "-1.25", "-2.75", "-4");
  s21_test_binary(s21_add, "-5", "2", "-3");
  s21_test_binary(s21_add, "5", "-2", "3");
  s21_test_binary(s21_add, "2", "-5", "-3");
  s21_test_binary(s21_add, "-2", "5", "3");
  s21_test_binary(s21_add, "-12.3400", "12.34", "0");
  s21_test_binary(s21_add, "0", "-0.000", "0");
  s21_test_binary(s21_add, "4294967295", "1", "4294967296");
  s21_test_binary(s21_add, "18446744073709551615", "1", "18446744073709551616");

  s21_test_binary(s21_sub, "7.5", "2.25", "5.25");
  s21_test_binary(s21_sub, "2.25", "7.5", "-5.25");
  s21_test_binary(s21_sub, "-7.5", "-2.25", "-5.25");
  s21_test_binary(s21_sub, "1", "-1", "2");
  s21_test_binary(s21_sub, "4294967296", "1", "4294967295");
  s21_test_binary(s21_sub, "18446744073709551616", "1", "18446744073709551615");

  s21_test_binary(s21_add, "1", "0.0000000000000000000000000001",
                  "1.0000000000000000000000000001");

  s21_test_binary(s21_add, "0.0000000000000000000000000001", "1",
                  "1.0000000000000000000000000001");

  s21_decimal alias = s21_test_decimal("1.2");
  ck_assert_int_eq(s21_add(alias, s21_test_decimal("2.3"), &alias), 0);
  s21_test_expect(alias, "3.5");
}
END_TEST

START_TEST(s21_test_arithmetic_rounding) {
  const char* maximum = "79228162514264337593543950335";

  s21_test_binary(s21_sub, maximum, "0.6", "79228162514264337593543950334");
  s21_test_binary(s21_sub, maximum, "0.5", "79228162514264337593543950334");
  s21_test_binary(s21_sub, maximum, "0.4", maximum);
  s21_test_binary(s21_add, maximum, "0.4", maximum);

  s21_test_binary(s21_add, "7922816251426433759354395033.5", "0.04",
                  "7922816251426433759354395033.5");
  s21_test_binary(s21_add, "7922816251426433759354395033.5", "0.05",
                  "7922816251426433759354395034");

  s21_test_binary(s21_add, maximum, "0.0000000000000000000000000001", maximum);

  s21_test_binary(s21_mul, "0.0000000000000000000000000001", "0.5", "0");
  s21_test_binary(s21_mul, "0.0000000000000000000000000001", "1.5",
                  "0.0000000000000000000000000002");
  s21_test_binary(s21_mul, "0.0000000000000000000000000001", "2.5",
                  "0.0000000000000000000000000002");
  s21_test_binary(s21_mul, "0.0000000000000000000000000001", "0.5001",
                  "0.0000000000000000000000000001");
  s21_test_binary(s21_mul, "-0.0000000000000000000000000001", "0.5001",
                  "-0.0000000000000000000000000001");

  s21_test_binary(s21_mul, "0.0000000000000000000000000001",
                  "0.0000000000000000000000000001", "0");
}
END_TEST

START_TEST(s21_test_multiplication) {
  s21_test_binary(s21_mul, "12.5", "0.08", "1");
  s21_test_binary(s21_mul, "-12.5", "0.08", "-1");
  s21_test_binary(s21_mul, "-12.5", "-0.08", "1");
  s21_test_binary(s21_mul, "123456789", "987654321", "121932631112635269");
  s21_test_binary(s21_mul, "4294967296", "4294967296", "18446744073709551616");
  s21_test_binary(s21_mul, "79228162514264337593543950335", "1",
                  "79228162514264337593543950335");
  s21_test_binary(s21_mul, "79228162514264337593543950335", "0", "0");
  s21_test_binary(s21_mul, "1.0000000000000000000000000000",
                  "1.0000000000000000000000000000", "1");
}
END_TEST

START_TEST(s21_test_division) {
  s21_test_binary(s21_div, "10", "4", "2.5");
  s21_test_binary(s21_div, "-10", "4", "-2.5");
  s21_test_binary(s21_div, "-10", "-4", "2.5");
  s21_test_binary(s21_div, "1", "8", "0.125");
  s21_test_binary(s21_div, "0", "123", "0");
  s21_test_binary(s21_div, "1.00", "0.2", "5");
  s21_test_binary(s21_div, "0.2", "1.00", "0.2");

  s21_test_binary(s21_div, "1", "3", "0.3333333333333333333333333333");
  s21_test_binary(s21_div, "2", "3", "0.6666666666666666666666666667");
  s21_test_binary(s21_div, "1", "6", "0.1666666666666666666666666667");

  s21_test_binary(s21_div, "79228162514264337593543950335", "10",
                  "7922816251426433759354395033.5");

  s21_test_binary(s21_div, "79228162514264337593543950335", "2",
                  "39614081257132168796771975168");

  s21_test_binary(s21_div, "79228162514264337593543950335",
                  "79228162514264337593543950335", "1");

  s21_test_binary(s21_div, "0.0000000000000000000000000001", "2", "0");
  s21_test_binary(s21_div, "0.0000000000000000000000000003", "2",
                  "0.0000000000000000000000000002");

  s21_test_binary(s21_div, "0.0000000000000000000000000001", "0.4",
                  "0.0000000000000000000000000002");

  s21_test_binary(s21_div, "0.0000000000000000000000000001", "0.3999",
                  "0.0000000000000000000000000003");

  /*
   * После округления коэффициент на масштабе 1 переполняется.
   * Требуется округление исходного результата на масштабе 0.
   */
  s21_test_binary(s21_div, "79228162514264337593543950328",
                  "9.999999999999999999999999999",
                  "7922816251426433759354395034");
}
END_TEST

START_TEST(s21_test_overflow) {
  s21_decimal maximum = s21_test_decimal("79228162514264337593543950335");
  s21_decimal minimum = s21_test_decimal("-79228162514264337593543950335");
  s21_decimal one = s21_test_decimal("1");
  s21_decimal two = s21_test_decimal("2");
  s21_decimal half = s21_test_decimal("0.5");
  s21_decimal zero = s21_test_decimal("0");
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_add(maximum, one, &result), 1);
  s21_test_expect(result, "0");

  ck_assert_int_eq(s21_sub(minimum, one, &result), 2);
  ck_assert_int_eq(s21_add(maximum, half, &result), 1);
  ck_assert_int_eq(s21_sub(minimum, half, &result), 2);

  ck_assert_int_eq(s21_mul(maximum, two, &result), 1);
  ck_assert_int_eq(s21_mul(minimum, two, &result), 2);
  ck_assert_int_eq(s21_mul(maximum, maximum, &result), 1);

  ck_assert_int_eq(s21_div(maximum, half, &result), 1);
  ck_assert_int_eq(s21_div(minimum, half, &result), 2);

  ck_assert_int_eq(s21_div(one, zero, &result), 3);
  ck_assert_int_eq(s21_div(zero, zero, &result), 3);

  zero.bits[3] = (int)UINT32_C(0x80000000);
  ck_assert_int_eq(s21_div(one, zero, &result), 3);

  /*
   * Целая часть равна MAX, дробная часть вызывает переполнение
   * непосредственно при округлении.
   */
  s21_decimal near_one = s21_test_decimal("1.0000000000000000000000000001");
  s21_decimal small = s21_test_decimal("0.0000000000000000000000000001");

  ck_assert_int_eq(s21_div(near_one, small, &result), 0);
  s21_test_expect(result, "10000000000000000000000000001");
}
END_TEST

static void s21_test_comparison_pair(const char* left, const char* right,
                                     int relation) {
  s21_decimal a = s21_test_decimal(left);
  s21_decimal b = s21_test_decimal(right);

  ck_assert_int_eq(s21_is_less(a, b), relation < 0);
  ck_assert_int_eq(s21_is_less_or_equal(a, b), relation <= 0);
  ck_assert_int_eq(s21_is_greater(a, b), relation > 0);
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), relation >= 0);
  ck_assert_int_eq(s21_is_equal(a, b), relation == 0);
  ck_assert_int_eq(s21_is_not_equal(a, b), relation != 0);
}

START_TEST(s21_test_comparisons) {
  s21_test_comparison_pair("1", "1.0000", 0);
  s21_test_comparison_pair("0", "-0.000", 0);
  s21_test_comparison_pair("-0", "0.000", 0);
  s21_test_comparison_pair("1", "2", -1);
  s21_test_comparison_pair("2", "1", 1);
  s21_test_comparison_pair("-1", "1", -1);
  s21_test_comparison_pair("1", "-1", 1);
  s21_test_comparison_pair("-2", "-1", -1);
  s21_test_comparison_pair("-1", "-2", 1);
  s21_test_comparison_pair("-1.00", "-1", 0);
  s21_test_comparison_pair("0", "-1", 1);
  s21_test_comparison_pair("-0", "1", -1);

  s21_test_comparison_pair("79228162514264337593543950335",
                           "7922816251426433759354395033.5", 1);

  s21_test_comparison_pair("0.0000000000000000000000000001", "0", 1);
}
END_TEST

START_TEST(s21_test_integer_conversion) {
  int values[] = {0, 1, -1, INT_MAX, INT_MIN, 123456789, -123456789};

  for (unsigned int i = 0; i < sizeof(values) / sizeof(values[0]); ++i) {
    s21_decimal decimal = {{0}};
    int restored = 0;

    ck_assert_int_eq(s21_from_int_to_decimal(values[i], &decimal), 0);
    ck_assert_int_eq(s21_from_decimal_to_int(decimal, &restored), 0);
    ck_assert_int_eq(restored, values[i]);
  }

  int result = 0;

  ck_assert_int_eq(s21_from_decimal_to_int(s21_test_decimal("0.9"), &result),
                   0);
  ck_assert_int_eq(result, 0);

  ck_assert_int_eq(
      s21_from_decimal_to_int(s21_test_decimal("-123.999"), &result), 0);
  ck_assert_int_eq(result, -123);

  ck_assert_int_eq(
      s21_from_decimal_to_int(s21_test_decimal("2147483647.9"), &result), 0);
  ck_assert_int_eq(result, INT_MAX);

  ck_assert_int_eq(
      s21_from_decimal_to_int(s21_test_decimal("-2147483648.9"), &result), 0);
  ck_assert_int_eq(result, INT_MIN);

  ck_assert_int_eq(
      s21_from_decimal_to_int(s21_test_decimal("2147483648"), &result), 1);
  ck_assert_int_eq(result, 0);

  ck_assert_int_eq(
      s21_from_decimal_to_int(s21_test_decimal("-2147483649"), &result), 1);

  ck_assert_int_eq(
      s21_from_decimal_to_int(s21_test_decimal("4294967296"), &result), 1);

  ck_assert_int_eq(s21_from_decimal_to_int(
                       s21_test_decimal("18446744073709551616"), &result),
                   1);
}
END_TEST

static void s21_test_float_input(float source, const char* expected) {
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_from_float_to_decimal(source, &result), 0);
  s21_test_expect(result, expected);
}

START_TEST(s21_test_float_conversion) {
  s21_test_float_input(0.0f, "0");
  s21_test_float_input(-0.0f, "0");
  s21_test_float_input(0.1f, "0.1");
  s21_test_float_input(-12.5f, "-12.5");
  s21_test_float_input(1.23456789f, "1.234568");

  s21_test_float_input(1234566.5f, "1234566");
  s21_test_float_input(1234567.5f, "1234568");

  s21_test_float_input(1e20f, "100000000000000000000");
  s21_test_float_input(1e-20f, "0.00000000000000000001");
  s21_test_float_input(1e-28f, "0.0000000000000000000000000001");
  s21_test_float_input(1.25e-28f, "0.0000000000000000000000000001");

  s21_test_float_input(nextafterf(0x1p96f, 0.0f),
                       "79228160000000000000000000000");

  s21_decimal decimal = {{0}};

  ck_assert_int_eq(s21_from_float_to_decimal(NAN, &decimal), 1);
  ck_assert_int_eq(s21_from_float_to_decimal(INFINITY, &decimal), 1);
  ck_assert_int_eq(s21_from_float_to_decimal(-INFINITY, &decimal), 1);
  ck_assert_int_eq(s21_from_float_to_decimal(0x1p96f, &decimal), 1);
  ck_assert_int_eq(s21_from_float_to_decimal(-0x1p96f, &decimal), 1);

  ck_assert_int_eq(s21_from_float_to_decimal(1e-30f, &decimal), 1);
  s21_test_expect(decimal, "0");
  ck_assert_int_eq(s21_from_float_to_decimal(-1e-30f, &decimal), 1);
  s21_test_expect(decimal, "0");

  float converted = 0.0f;

  ck_assert_int_eq(
      s21_from_decimal_to_float(s21_test_decimal("-123.125"), &converted), 0);
  ck_assert(converted == -123.125f);

  ck_assert_int_eq(
      s21_from_decimal_to_float(s21_test_decimal("0.1"), &converted), 0);
  ck_assert(converted == 0.1f);

  ck_assert_int_eq(
      s21_from_decimal_to_float(
          s21_test_decimal("79228162514264337593543950335"), &converted),
      0);
  ck_assert(converted == 0x1p96f);

  ck_assert_int_eq(
      s21_from_decimal_to_float(
          s21_test_decimal("0.0000000000000000000000000001"), &converted),
      0);
  ck_assert(converted == 1e-28f);
}
END_TEST

START_TEST(s21_test_other_functions) {
  s21_test_unary(s21_truncate, "123.999", "123");
  s21_test_unary(s21_truncate, "-123.999", "-123");
  s21_test_unary(s21_truncate, "-0.999", "0");
  s21_test_unary(s21_truncate, "123.000", "123");
  s21_test_unary(s21_truncate, "0", "0");

  s21_test_unary(s21_floor, "123.999", "123");
  s21_test_unary(s21_floor, "-123.001", "-124");
  s21_test_unary(s21_floor, "-123.000", "-123");
  s21_test_unary(s21_floor, "-0.001", "-1");
  s21_test_unary(s21_floor, "0", "0");

  s21_test_unary(s21_round, "2.49", "2");
  s21_test_unary(s21_round, "2.50", "3");
  s21_test_unary(s21_round, "-2.49", "-2");
  s21_test_unary(s21_round, "-2.50", "-3");
  s21_test_unary(s21_round, "0.5000", "1");
  s21_test_unary(s21_round, "12", "12");
  s21_test_unary(s21_round, "0", "0");

  s21_test_unary(s21_negate, "12.3400", "-12.34");
  s21_test_unary(s21_negate, "-12.34", "12.34");
  s21_test_unary(s21_negate, "0", "0");

  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_truncate(s21_test_decimal("-123.0000"), &result), 0);
  ck_assert_uint_eq(((uint32_t)result.bits[3] >> 16) & UINT32_C(0xFF), 0);

  s21_decimal source = s21_test_decimal("12.3400");
  ck_assert_int_eq(s21_negate(source, &result), 0);

  ck_assert_int_eq(s21_negate(source, NULL), 1);
  ck_assert_int_eq(s21_round(source, NULL), 1);
  ck_assert_int_eq(s21_floor(source, NULL), 1);
  ck_assert_int_eq(s21_truncate(source, NULL), 1);

  for (int i = 0; i < 3; ++i) {
    ck_assert_int_eq(result.bits[i], source.bits[i]);
  }

  ck_assert_uint_eq((uint32_t)result.bits[3],
                    (uint32_t)source.bits[3] ^ UINT32_C(0x80000000));

  ck_assert_int_eq(s21_negate(source, &source), 0);
  s21_test_expect(source, "-12.34");
}
END_TEST

START_TEST(s21_test_invalid_arguments) {
  s21_decimal valid = s21_test_decimal("1");
  s21_decimal invalid = valid;
  s21_decimal result = {{0}};

  invalid.bits[3] = 29 << 16;

  s21_binary_operation binary[] = {s21_add, s21_sub, s21_mul, s21_div};

  for (unsigned int i = 0; i < sizeof(binary) / sizeof(binary[0]); ++i) {
    ck_assert_int_eq(binary[i](valid, valid, NULL), 1);
    ck_assert_int_eq(binary[i](invalid, valid, &result), 1);
    ck_assert_int_eq(binary[i](valid, invalid, &result), 1);
  }

  s21_unary_operation unary[] = {s21_floor, s21_round, s21_truncate,
                                 s21_negate};

  for (unsigned int i = 0; i < sizeof(unary) / sizeof(unary[0]); ++i) {
    ck_assert_int_eq(unary[i](valid, NULL), 1);
    ck_assert_int_eq(unary[i](invalid, &result), 1);
  }

  int integer = 0;
  float floating = 0.0f;

  ck_assert_int_eq(s21_from_int_to_decimal(1, NULL), 1);
  ck_assert_int_eq(s21_from_float_to_decimal(1.0f, NULL), 1);
  ck_assert_int_eq(s21_from_decimal_to_int(valid, NULL), 1);
  ck_assert_int_eq(s21_from_decimal_to_float(valid, NULL), 1);
  ck_assert_int_eq(s21_from_decimal_to_int(invalid, &integer), 1);
  ck_assert_int_eq(s21_from_decimal_to_float(invalid, &floating), 1);

  invalid = valid;
  invalid.bits[3] = 1;
  ck_assert_int_eq(s21_add(invalid, valid, &result), 1);

  invalid.bits[3] = 1 << 24;
  ck_assert_int_eq(s21_negate(invalid, &result), 1);
}
END_TEST

static uint32_t s21_test_random(uint32_t* state) {
  *state = *state * UINT32_C(1664525) + UINT32_C(1013904223);
  return *state;
}

START_TEST(s21_test_random_integer_arithmetic) {
  uint32_t state = 123456789;

  for (int i = 0; i < 300; ++i) {
    int a = (int)(s21_test_random(&state) % 40001) - 20000;
    int b = (int)(s21_test_random(&state) % 40001) - 20000;

    if (b == 0) {
      b = 1;
    }

    s21_decimal decimal_a = {{0}};
    s21_decimal decimal_b = {{0}};
    s21_decimal result = {{0}};
    s21_decimal expected = {{0}};

    ck_assert_int_eq(s21_from_int_to_decimal(a, &decimal_a), 0);
    ck_assert_int_eq(s21_from_int_to_decimal(b, &decimal_b), 0);

    ck_assert_int_eq(s21_add(decimal_a, decimal_b, &result), 0);
    ck_assert_int_eq(s21_from_int_to_decimal(a + b, &expected), 0);
    ck_assert_int_eq(s21_is_equal(result, expected), 1);

    ck_assert_int_eq(s21_sub(decimal_a, decimal_b, &result), 0);
    ck_assert_int_eq(s21_from_int_to_decimal(a - b, &expected), 0);
    ck_assert_int_eq(s21_is_equal(result, expected), 1);

    ck_assert_int_eq(s21_mul(decimal_a, decimal_b, &result), 0);
    ck_assert_int_eq(s21_from_int_to_decimal(a * b, &expected), 0);
    ck_assert_int_eq(s21_is_equal(result, expected), 1);

    s21_decimal restored = {{0}};

    ck_assert_int_eq(s21_div(result, decimal_b, &restored), 0);
    ck_assert_int_eq(s21_is_equal(restored, decimal_a), 1);

    ck_assert_int_eq(s21_is_less(decimal_a, decimal_b), a < b);
    ck_assert_int_eq(s21_is_equal(decimal_a, decimal_b), a == b);
  }
}
END_TEST

static Suite* s21_decimal_suite(void) {
  Suite* suite = suite_create("s21_decimal");
  TCase* test_case = tcase_create("decimal");

  tcase_set_timeout(test_case, 30);

  tcase_add_test(test_case, s21_test_add_sub);
  tcase_add_test(test_case, s21_test_arithmetic_rounding);
  tcase_add_test(test_case, s21_test_multiplication);
  tcase_add_test(test_case, s21_test_division);
  tcase_add_test(test_case, s21_test_overflow);
  tcase_add_test(test_case, s21_test_comparisons);
  tcase_add_test(test_case, s21_test_integer_conversion);
  tcase_add_test(test_case, s21_test_float_conversion);
  tcase_add_test(test_case, s21_test_other_functions);
  tcase_add_test(test_case, s21_test_invalid_arguments);
  tcase_add_test(test_case, s21_test_random_integer_arithmetic);

  suite_add_tcase(suite, test_case);

  return suite;
}

int main(void) {
  Suite* suite = s21_decimal_suite();
  SRunner* runner = srunner_create(suite);

  /*
   * Без fork проще собирать покрытие и запускать санитайзеры.
   */
  srunner_set_fork_status(runner, CK_NOFORK);
  srunner_run_all(runner, CK_NORMAL);

  int failed = srunner_ntests_failed(runner);

  srunner_free(runner);

  return failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}