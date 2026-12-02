#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "s21_decimal_internal.h"

/*
Возвращает степень десятки, хранящуюся в decimal.
 */
static int get_scale(s21_decimal src) {
  return (int)(((uint32_t)src.bits[3] >> 16) & 0xFFU);
}

/*
Раскладывает 96-битную мантиссу decimal по трём словам.
 */
static void unpack_decimal(s21_decimal src, uint32_t* low, uint32_t* mid,
                           uint32_t* high) {
  *low = (uint32_t)src.bits[0];
  *mid = (uint32_t)src.bits[1];
  *high = (uint32_t)src.bits[2];
}

/*
Проверяет корректность служебных битов decimal.
 */
static bool is_invalid_decimal(s21_decimal src) {
  uint32_t temp = (uint32_t)src.bits[3] & ~S21_SIGN_MASK;

  return ((temp & ~0x00FF0000U) != 0 || get_scale(src) > 28);
}

/*
Делит 96-битную мантиссу decimal на 10.
 */
static void divide_decimal_by_10(uint32_t* low, uint32_t* mid, uint32_t* high) {
  uint32_t remainder = *high % 10U;
  *high /= 10U;

  uint64_t current = ((uint64_t)remainder << 32) | *mid;
  *mid = (uint32_t)(current / 10U);
  remainder = (uint32_t)(current % 10U);

  current = ((uint64_t)remainder << 32) | *low;
  *low = (uint32_t)(current / 10U);
}

/*
Умножает 96-битную мантиссу decimal на 10.
 */
static void multiply_decimal_by_10(uint32_t* low, uint32_t* mid,
                                   uint32_t* high) {
  /* Младшее слово: результат до 64 бит, старшая половина уйдёт в перенос. */
  uint64_t current = (uint64_t)*low * 10U;
  *low = (uint32_t)current;

  /* Среднее слово: умножаем и добавляем перенос из младшего. */
  current = (uint64_t)*mid * 10U + (current >> 32);
  *mid = (uint32_t)current;

  /* Старшее слово: то же самое, перенос из среднего. */
  current = (uint64_t)*high * 10U + (current >> 32);
  *high = (uint32_t)current;
}

/*
Возвращает остаток от деления 96-битной мантиссы на 10.
 */
static uint32_t decimal_remainder_by_10(uint32_t low, uint32_t mid,
                                        uint32_t high) {
  /* Делим столбиком сверху вниз, ведём только остаток. */
  uint32_t remainder = high % 10U;

  uint64_t current = ((uint64_t)remainder << 32) | mid;
  remainder = (uint32_t)(current % 10U);

  current = ((uint64_t)remainder << 32) | low;

  return (uint32_t)(current % 10U);
}

/*
Преобразует число типа int в s21_decimal.
 */
int s21_from_int_to_decimal(int src, s21_decimal* dst) {
  int result = 0;

  if (dst == NULL) {
    result = 1;
  } else {
    memset(dst, 0, sizeof(s21_decimal));

    long long value = src;
    bool is_negative = value < 0;

    if (is_negative) {
      value = -value;
    }

    dst->bits[0] = (int)(uint32_t)value;

    if (is_negative) {
      dst->bits[3] = (int)S21_SIGN_MASK;
    }
  }

  return result;
}

/*
Преобразует s21_decimal в число типа int.
 */
int s21_from_decimal_to_int(s21_decimal src, int* dst) {
  int result = 0;

  if (dst == NULL) {
    result = 1;
  } else {
    *dst = 0;

    if (is_invalid_decimal(src)) {
      result = 1;
    } else {
      int scale = get_scale(src);
      bool is_negative = s21_decimal_sign(src) != 0;

      uint32_t low = 0;
      uint32_t mid = 0;
      uint32_t high = 0;
      unpack_decimal(src, &low, &mid, &high);

      /* Отбрасываем дробную часть. */
      for (int i = 0; i < scale; i++) {
        divide_decimal_by_10(&low, &mid, &high);
      }

      if (high != 0 || mid != 0) {
        result = 1;
      } else if (!is_negative && low > (uint32_t)INT_MAX) {
        result = 1;
      } else if (is_negative && low > 2147483648U) {
        result = 1;
      } else if (is_negative && low == 2147483648U) {
        *dst = INT_MIN;
      } else {
        *dst = is_negative ? -(int)low : (int)low;
      }
    }
  }

  return result;
}

/*
Преобразует s21_decimal в число типа float.
 */
int s21_from_decimal_to_float(s21_decimal src, float* dst) {
  int result = 0;

  if (dst == NULL || is_invalid_decimal(src)) {
    result = 1;
  } else {
    int scale = get_scale(src);
    bool is_negative = s21_decimal_sign(src) != 0;

    uint32_t low = 0;
    uint32_t mid = 0;
    uint32_t high = 0;
    unpack_decimal(src, &low, &mid, &high);

    /* Собираем 96-битную мантиссу: high * 2^64 + mid * 2^32 + low. */
    long double value = (long double)high * 18446744073709551616.0L;
    value += (long double)mid * 4294967296.0L;
    value += (long double)low;

    long double divisor = 1.0L;
    for (int i = 0; i < scale; i++) {
      divisor *= 10.0L;
    }
    value /= divisor;

    if (is_negative) {
      value = -value;
    }

    *dst = (float)value;
  }

  return result;
}

/*
Возвращает true, если число типа float нельзя преобразовать в decimal.
 */
static bool is_invalid_float(float src) {
  bool result = false;

  if (src != src) { /* NaN не равен сам себе. */
    result = true;
  } else {
    float abs_value = src < 0 ? -src : src;

    if (abs_value != 0.0f && abs_value < 1e-28f) {
      result = true;
    } else if (abs_value >= 7.9228162514264337e28f) { /* И бесконечность. */
      result = true;
    }
  }

  return result;
}

/*
Раскладывает модуль числа float на мантиссу и степень десятки.
 */
static void split_float(float src, unsigned long long* mantissa, int* scale) {
  long double value = src < 0 ? -src : src;

  /* Нормализация в [1, 10): order помнит, на сколько сдвинули. */
  int order = 0;
  while (value >= 10.0L) {
    value /= 10.0L;
    order++;
  }
  while (value < 1.0L) {
    value *= 10.0L;
    order--;
  }

  /* Обычно берём 6 цифр после точки (итого 7 значащих),
     но при scale больше 28 приходится меньше. */
  int digits = 6;
  if (6 - order > 28) {
    digits = 28 + order;
  }
  for (int i = 0; i < digits; i++) {
    value *= 10.0L;
  }

  for (int i = digits; i < 0; i++) {
    value /= 10.0L;
  }
  /* Банковское округление отброшенного хвоста. */
  *mantissa = (unsigned long long)value;
  long double frac = value - (long double)*mantissa;
  if (frac > 0.5L) {
    (*mantissa)++;
  } else if (frac == 0.5L && *mantissa % 2 == 1) {
    (*mantissa)++; /* Нечётную поднимаем до чётной. */
  }

  *scale = digits - order;
}

/*
Укладывает мантиссу, степень десятки и знак в decimal.
 */
static void pack_decimal(unsigned long long mantissa, int scale, int sign,
                         s21_decimal* dst) {
  uint32_t low = (uint32_t)(mantissa & 0xFFFFFFFFULL);
  uint32_t mid = (uint32_t)((mantissa >> 32) & 0xFFFFFFFFULL);
  uint32_t high = 0;

  /* Отрицательный scale недопустим: растим мантиссу в 96 битах. */
  while (scale < 0) {
    multiply_decimal_by_10(&low, &mid, &high);
    scale++;
  }

  /* Убираем хвостовые нули, значение при этом не меняется. */
  while (scale > 0 && decimal_remainder_by_10(low, mid, high) == 0) {
    divide_decimal_by_10(&low, &mid, &high);
    scale--;
  }

  dst->bits[0] = (int)low;
  dst->bits[1] = (int)mid;
  dst->bits[2] = (int)high;
  dst->bits[3] = (int)(((uint32_t)scale << 16) | (sign ? S21_SIGN_MASK : 0U));
}

/*
Преобразует число типа float в s21_decimal.
 */
int s21_from_float_to_decimal(float src, s21_decimal* dst) {
  int result = 0;

  if (dst == NULL) {
    result = 1;
  } else {
    memset(dst, 0, sizeof(s21_decimal));

    if (is_invalid_float(src)) {
      result = 1;
    } else if (src != 0.0f) { /* Ноль уже записан обнулением bits. */
      unsigned long long mantissa = 0;
      int scale = 0;

      split_float(src, &mantissa, &scale);
      pack_decimal(mantissa, scale, src < 0 ? 1 : 0, dst);
    }
  }

  return result;
}