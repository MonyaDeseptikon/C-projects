#include "s21_decimal_internal.h"

int s21_decimal_scale(s21_decimal value) {
  return (int)(((uint32_t)value.bits[3] >> 16) & 0xFF);
}

int s21_decimal_sign(s21_decimal value) {
  return ((uint32_t)value.bits[3] & S21_SIGN_MASK) != 0;
}

int s21_decimal_valid(s21_decimal value) {
  uint32_t control = (uint32_t)value.bits[3];

  return (control & S21_RESERVED_MASK) == 0 && s21_decimal_scale(value) <= 28;
}

void s21_align(s21_decimal value_1, s21_decimal value_2, s21_big* a, s21_big* b,
               int* scale) {
  int scale_1 = s21_decimal_scale(value_1);
  int scale_2 = s21_decimal_scale(value_2);

  s21_big_from_decimal(value_1, a);
  s21_big_from_decimal(value_2, b);
  *scale = scale_1 > scale_2 ? scale_1 : scale_2;

  for (int i = scale_1; i < *scale; ++i) {
    s21_big_mul10(a);
  }

  for (int i = scale_2; i < *scale; ++i) {
    s21_big_mul10(b);
  }
}

/*
Сдвигает мантиссу на разряд вниз, сохраняя отброшенную цифру.
 */
static void s21_shift_down(s21_big* magnitude, uint32_t* guard, int* sticky,
                           int* scale) {
  *sticky = *sticky || *guard != 0;
  *guard = s21_big_div10(magnitude);
  --*scale;
}

/*
Проверяет, нужно ли банковское округление вверх.
 */
static int s21_needs_round_up(uint32_t guard, int sticky,
                              const s21_big* value) {
  return guard > 5 ||
         (guard == 5 && (sticky || (value->bits[0] & UINT32_C(1))));
}

/*
Записывает мантиссу, степень десятки и знак в decimal.
 */
static void s21_store_decimal(const s21_big* magnitude, int scale, int sign,
                              s21_decimal* result) {
  uint32_t control = (uint32_t)scale << 16;

  for (int i = 0; i < 3; ++i) {
    result->bits[i] = (int)magnitude->bits[i];
  }

  if (sign && !s21_big_is_zero(magnitude)) {
    control |= S21_SIGN_MASK;
  }

  result->bits[3] = (int)control;
}

int s21_pack(s21_big magnitude, int scale, int sign, s21_decimal* result) {
  int status = 0;
  uint32_t guard = 0;
  int sticky = 0;
  int finished = 0;

  *result = (s21_decimal){{0}};

  while (!finished && status == 0) {
    int ready = scale <= 28 && s21_big_fits96(&magnitude);
    s21_big rounded = magnitude;

    if (ready && s21_needs_round_up(guard, sticky, &magnitude)) {
      s21_big_add_small(&rounded, 1);
    }

    if (ready && s21_big_fits96(&rounded)) {
      s21_store_decimal(&rounded, scale, sign, result);
      finished = 1;
    } else if (scale == 0) {
      status = sign ? 2 : 1;
    } else {
      s21_shift_down(&magnitude, &guard, &sticky, &scale);
    }
  }

  return status;
}

/*
Готовит результат к записи и проверяет корректность операндов.
 */
static int s21_operands_ready(s21_decimal value_1, s21_decimal value_2,
                              s21_decimal* result) {
  int ready = 0;

  if (result != 0) {
    *result = (s21_decimal){{0}};
    ready = s21_decimal_valid(value_1) && s21_decimal_valid(value_2);
  }

  return ready;
}

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  int status = 1;

  if (s21_operands_ready(value_1, value_2, result)) {
    s21_big a;
    s21_big b;
    s21_big magnitude;
    int scale = 0;
    int sign_1 = s21_decimal_sign(value_1);
    int sign_2 = s21_decimal_sign(value_2);
    int sign = sign_1;

    s21_align(value_1, value_2, &a, &b, &scale);

    if (sign_1 == sign_2) {
      s21_big_add(&a, &b, &magnitude);
    } else {
      int comparison = s21_big_compare(&a, &b);

      if (comparison >= 0) {
        s21_big_sub(&a, &b, &magnitude);
      } else {
        s21_big_sub(&b, &a, &magnitude);
        sign = sign_2;
      }
    }

    status = s21_pack(magnitude, scale, sign, result);
  }

  return status;
}

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  uint32_t control = (uint32_t)value_2.bits[3];

  value_2.bits[3] = (int)(control ^ S21_SIGN_MASK);

  return s21_add(value_1, value_2, result);
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  int status = 1;

  if (s21_operands_ready(value_1, value_2, result)) {
    s21_big a;
    s21_big b;
    s21_big magnitude;

    s21_big_from_decimal(value_1, &a);
    s21_big_from_decimal(value_2, &b);

    s21_big_mul(&a, &b, &magnitude);

    int scale = s21_decimal_scale(value_1) + s21_decimal_scale(value_2);

    int sign = s21_decimal_sign(value_1) ^ s21_decimal_sign(value_2);

    status = s21_pack(magnitude, scale, sign, result);
  }

  return status;
}

/*
Добирает дробные разряды частного, пока они помещаются в 96 бит.
 */
static void s21_div_expand(const s21_big* denominator, s21_big* quotient,
                           s21_big* remainder, int* scale) {
  int stopped = 0;

  while (!stopped && *scale < 28 && !s21_big_is_zero(remainder)) {
    s21_big next_numerator = *remainder;
    s21_big next_remainder;
    s21_big digit;
    s21_big candidate = *quotient;

    s21_big_mul10(&next_numerator);
    s21_big_div(&next_numerator, denominator, &digit, &next_remainder);

    s21_big_mul10(&candidate);
    s21_big_add_small(&candidate, digit.bits[0]);

    if (s21_big_fits96(&candidate)) {
      *quotient = candidate;
      *remainder = next_remainder;
      ++*scale;
    } else {
      stopped = 1;
    }
  }
}

/*
Округляет частное. Возвращает 1, если результат не помещается в decimal.
 */
static int s21_div_round(s21_big* quotient, const s21_big* remainder,
                         const s21_big* denominator, int* scale,
                         s21_big* rounded) {
  int overflow = 0;

  *rounded = *quotient;
  s21_big_round_ratio(rounded, remainder, denominator);

  if (!s21_big_fits96(rounded)) {
    if (*scale == 0) {
      overflow = 1;
    } else {
      uint32_t guard = s21_big_div10(quotient);
      int sticky = !s21_big_is_zero(remainder);

      --*scale;

      if (s21_needs_round_up(guard, sticky, quotient)) {
        s21_big_add_small(quotient, 1);
      }

      *rounded = *quotient;
    }
  }

  return overflow;
}

static int s21_div_magnitudes(s21_big numerator, s21_big denominator, int sign,
                              s21_decimal* result) {
  s21_big quotient;
  s21_big remainder;
  s21_big rounded;
  int scale = 0;
  int status = 0;

  s21_big_div(&numerator, &denominator, &quotient, &remainder);

  if (!s21_big_fits96(&quotient)) {
    status = sign ? 2 : 1;
  } else {
    s21_div_expand(&denominator, &quotient, &remainder, &scale);

    if (s21_div_round(&quotient, &remainder, &denominator, &scale, &rounded)) {
      status = sign ? 2 : 1;
    } else {
      status = s21_pack(rounded, scale, sign, result);
    }
  }

  return status;
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  int status = 1;

  if (s21_operands_ready(value_1, value_2, result)) {
    s21_big numerator;
    s21_big denominator;
    int scale = 0;

    int sign = s21_decimal_sign(value_1) ^ s21_decimal_sign(value_2);

    s21_align(value_1, value_2, &numerator, &denominator, &scale);

    if (s21_big_is_zero(&denominator)) {
      status = 3;
    } else {
      status = s21_div_magnitudes(numerator, denominator, sign, result);
    }
  }

  return status;
}