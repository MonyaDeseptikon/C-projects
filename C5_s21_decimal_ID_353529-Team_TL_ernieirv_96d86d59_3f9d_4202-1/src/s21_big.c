#include "s21_decimal_internal.h"

void s21_big_from_decimal(s21_decimal src, s21_big* dst) {
  for (int i = 0; i < 8; i++) {
    dst->bits[i] = 0;
  }

  dst->bits[0] = (uint32_t)src.bits[0];
  dst->bits[1] = (uint32_t)src.bits[1];
  dst->bits[2] = (uint32_t)src.bits[2];
}

int s21_big_is_zero(const s21_big* value) {
  int result = 1;

  for (int i = 0; i < 8 && result; i++) {
    if (value->bits[i] != 0) {
      result = 0;
    }
  }

  return result;
}

int s21_big_fits96(const s21_big* value) {
  int result = 1;

  for (int i = 3; i < 8 && result; i++) {
    if (value->bits[i] != 0) {
      result = 0;
    }
  }

  return result;
}

int s21_big_compare(const s21_big* a, const s21_big* b) {
  int result = 0;

  for (int i = 7; i >= 0 && result == 0; i--) {
    if (a->bits[i] > b->bits[i]) {
      result = 1;
    } else if (a->bits[i] < b->bits[i]) {
      result = -1;
    }
  }

  return result;
}

int s21_big_add(const s21_big* a, const s21_big* b, s21_big* result) {
  uint64_t carry = 0;

  for (int i = 0; i < 8; i++) {
    uint64_t sum = (uint64_t)a->bits[i] + b->bits[i] + carry;

    result->bits[i] = (uint32_t)sum;
    carry = sum >> 32;
  }

  return carry != 0;
}

int s21_big_sub(const s21_big* a, const s21_big* b, s21_big* result) {
  uint64_t borrow = 0;

  for (int i = 0; i < 8; i++) {
    uint64_t subtrahend = (uint64_t)b->bits[i] + borrow;

    if ((uint64_t)a->bits[i] >= subtrahend) {
      result->bits[i] = (uint32_t)((uint64_t)a->bits[i] - subtrahend);
      borrow = 0;
    } else {
      result->bits[i] = (uint32_t)(((1ULL << 32) + a->bits[i]) - subtrahend);
      borrow = 1;
    }
  }

  return borrow != 0;
}

int s21_big_mul(const s21_big* a, const s21_big* b, s21_big* result) {
  s21_big temp = {{0}};
  int overflow = 0;

  for (int i = 0; i < 8; i++) {
    uint64_t carry = 0;

    for (int j = 0; j + i < 8; j++) {
      uint64_t current =
          (uint64_t)a->bits[i] * b->bits[j] + temp.bits[i + j] + carry;

      temp.bits[i + j] = (uint32_t)current;
      carry = current >> 32;
    }

    if (carry != 0) {
      overflow = 1;
    }
  }

  *result = temp;

  return overflow;
}

int s21_big_mul10(s21_big* value) {
  uint64_t carry = 0;

  for (int i = 0; i < 8; i++) {
    uint64_t product = (uint64_t)value->bits[i] * 10 + carry;

    value->bits[i] = (uint32_t)product;
    carry = product >> 32;
  }

  return carry != 0;
}

uint32_t s21_big_div10(s21_big* value) {
  uint64_t remainder = 0;

  for (int i = 7; i >= 0; i--) {
    uint64_t current = (remainder << 32) | value->bits[i];

    value->bits[i] = (uint32_t)(current / 10);
    remainder = current % 10;
  }

  return (uint32_t)remainder;
}

/* Helpers for division */

static int s21_big_get_bit(const s21_big* value, int bit) {
  int word = bit / 32;
  int offset = bit % 32;

  return (value->bits[word] >> offset) & 1U;
}

static void s21_big_set_bit(s21_big* value, int bit) {
  int word = bit / 32;
  int offset = bit % 32;

  value->bits[word] |= (uint32_t)1 << offset;
}

static void s21_big_shift_left_one(s21_big* value) {
  uint32_t carry = 0;

  for (int i = 0; i < 8; i++) {
    uint32_t next_carry = value->bits[i] >> 31;

    value->bits[i] = (value->bits[i] << 1) | carry;

    carry = next_carry;
  }
}

/* Division */

void s21_big_div(const s21_big* dividend, const s21_big* divisor,
                 s21_big* quotient, s21_big* remainder) {
  *quotient = (s21_big){{0}};
  *remainder = (s21_big){{0}};

  if (s21_big_is_zero(divisor)) {
    *remainder = *dividend;
    return;
  } else {
    for (int bit = 255; bit >= 0; bit--) {
      s21_big_shift_left_one(remainder);

      if (s21_big_get_bit(dividend, bit)) {
        remainder->bits[0] |= 1U;
      }

      if (s21_big_compare(remainder, divisor) >= 0) {
        s21_big_sub(remainder, divisor, remainder);
        s21_big_set_bit(quotient, bit);
      }
    }
  }
}

int s21_big_round_ratio(s21_big* quotient, const s21_big* remainder,
                        const s21_big* divisor) {
  int result = 0;
  s21_big doubled = *remainder;

  if (!s21_big_add(&doubled, &doubled, &doubled)) {
    int comparison = s21_big_compare(&doubled, divisor);

    if (comparison > 0 || (comparison == 0 && (quotient->bits[0] & 1U))) {
      result = s21_big_add_small(quotient, 1);
    }
  } else {
    result = 1;
  }

  return result;
}

int s21_big_add_small(s21_big* value, uint32_t addend) {
  uint64_t sum = (uint64_t)value->bits[0] + addend;
  value->bits[0] = (uint32_t)sum;

  uint64_t carry = sum >> 32;

  for (int i = 1; i < 8 && carry != 0; i++) {
    sum = (uint64_t)value->bits[i] + carry;
    value->bits[i] = (uint32_t)sum;
    carry = sum >> 32;
  }

  return carry != 0;
}