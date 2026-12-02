#include <stdbool.h>
#include <stdint.h>

#include "s21_decimal.h"
#include "s21_decimal_internal.h"

static bool s21_is_zero(s21_decimal value) {
  return value.bits[0] == 0 && value.bits[1] == 0 && value.bits[2] == 0;
}

static int s21_compare_absolute(s21_decimal value_1, s21_decimal value_2) {
  s21_big a;
  s21_big b;
  int scale = 0;
  int result = 0;

  s21_align(value_1, value_2, &a, &b, &scale);
  result = s21_big_compare(&a, &b);
  return result;
}

int s21_compare(s21_decimal value_1, s21_decimal value_2) {
  int result = 0;
  int negative_1 = s21_decimal_sign(value_1);
  int negative_2 = s21_decimal_sign(value_2);

  if (s21_is_zero(value_1) && s21_is_zero(value_2)) {
    result = 0;
  } else if (negative_1 != negative_2) {
    result = negative_1 ? -1 : 1;
  } else {
    result = s21_compare_absolute(value_1, value_2);

    if (negative_1) {
      result = -result;
    }
  }
  return result;
}

int s21_is_less(s21_decimal value_1, s21_decimal value_2) {
  return s21_compare(value_1, value_2) < 0;
}

int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2) {
  return s21_compare(value_1, value_2) <= 0;
}

int s21_is_greater(s21_decimal value_1, s21_decimal value_2) {
  return s21_compare(value_1, value_2) > 0;
}

int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2) {
  return s21_compare(value_1, value_2) >= 0;
}

int s21_is_equal(s21_decimal value_1, s21_decimal value_2) {
  return s21_compare(value_1, value_2) == 0;
}

int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2) {
  return s21_compare(value_1, value_2) != 0;
}