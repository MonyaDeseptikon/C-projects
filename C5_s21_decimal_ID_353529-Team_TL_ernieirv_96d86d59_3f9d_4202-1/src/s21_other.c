#include <stddef.h>
#include <stdint.h>

#include "s21_decimal.h"
#include "s21_decimal_internal.h"

enum { S21_TRUNCATE_MODE = 0, S21_FLOOR_MODE = 1, S21_ROUND_MODE = 2 };

static int s21_to_integer(s21_decimal value, int mode, s21_decimal* result) {
  int status = 1;

  if (result != 0) {
    *result = (s21_decimal){{0}};

    if (s21_decimal_valid(value)) {
      s21_big magnitude;
      s21_big_from_decimal(value, &magnitude);
      int scale = s21_decimal_scale(value);
      int sign = s21_decimal_sign(value);
      uint32_t guard = 0;
      int sticky = 0;

      for (int i = 0; i < scale; ++i) {
        sticky = sticky || guard != 0;
        guard = s21_big_div10(&magnitude);
      }

      int increment = 0;

      if (mode == S21_FLOOR_MODE) {
        increment = sign && (guard != 0 || sticky);
      } else if (mode == S21_ROUND_MODE) {
        increment = guard >= 5;
      }

      if (increment) {
        s21_big_add_small(&magnitude, 1);
      }

      status = s21_pack(magnitude, 0, sign, result) == 0 ? 0 : 1;
    }
  }

  return status;
}

int s21_floor(s21_decimal value, s21_decimal* result) {
  return s21_to_integer(value, S21_FLOOR_MODE, result);
}

int s21_round(s21_decimal value, s21_decimal* result) {
  return s21_to_integer(value, S21_ROUND_MODE, result);
}

int s21_truncate(s21_decimal value, s21_decimal* result) {
  return s21_to_integer(value, S21_TRUNCATE_MODE, result);
}

int s21_negate(s21_decimal value, s21_decimal* result) {
  int status = 1;

  if (result != 0) {
    *result = (s21_decimal){{0}};

    if (s21_decimal_valid(value)) {
      *result = value;
      result->bits[3] = (int)((uint32_t)value.bits[3] ^ S21_SIGN_MASK);
      status = 0;
    }
  }

  return status;
}