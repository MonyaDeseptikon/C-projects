#ifndef S21_DECIMAL_INTERNAL_H_
#define S21_DECIMAL_INTERNAL_H_

#include <stdint.h>

#include "s21_decimal.h"

#define S21_SIGN_MASK 0x80000000U
#define S21_RESERVED_MASK 0x7F00FFFFU

typedef struct {
  uint32_t bits[8];
} s21_big;

void s21_big_from_decimal(s21_decimal src, s21_big* dst);
int s21_big_is_zero(const s21_big* value);
int s21_big_fits96(const s21_big* value);
int s21_big_compare(const s21_big* a, const s21_big* b);

int s21_big_add(const s21_big* a, const s21_big* b, s21_big* result);
int s21_big_sub(const s21_big* a, const s21_big* b, s21_big* result);
int s21_big_mul(const s21_big* a, const s21_big* b, s21_big* result);

int s21_big_mul10(s21_big* value);
uint32_t s21_big_div10(s21_big* value);
int s21_big_add_small(s21_big* value, uint32_t addend);

void s21_big_div(const s21_big* dividend, const s21_big* divisor,
                 s21_big* quotient, s21_big* remainder);
int s21_big_round_ratio(s21_big* quotient, const s21_big* remainder,
                        const s21_big* divisor);

int s21_decimal_scale(s21_decimal value);
int s21_decimal_sign(s21_decimal value);
int s21_decimal_valid(s21_decimal value);
int s21_compare(s21_decimal value_1, s21_decimal value_2);

void s21_align(s21_decimal value_1, s21_decimal value_2, s21_big* a, s21_big* b,
               int* scale);
int s21_pack(s21_big magnitude, int scale, int sign, s21_decimal* result);

#endif  // S21_DECIMAL_INTERNAL_H_