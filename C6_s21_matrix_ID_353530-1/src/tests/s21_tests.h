#ifndef S21_TESTS_H
#define S21_TESTS_H
// #define S21_TEST_UNIT_H

#include <check.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#include "../s21_matrix.h"

#define BLUE "\033[0;34m"
#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define RESET "\033[0m"

typedef struct {
  int rows, cols;
} m_size;

// корректные размеры матриц
static const m_size s21_m_sizes[] = {
    {1, 2}, {10, 20}, {5, 1}, {2, 5}, {100, 100}};

// некорректные размеры матриц
static const m_size s21_i_m_sizes[] = {
    {0, 2},  {2, 0}, {-5, -2}, {-2, 5},
    {2, -5}, {INT_MAX, 1}, {1, INT_MAX}, {INT_MAX, INT_MAX}};

#define SIZES_LEN (sizeof(s21_m_sizes) / sizeof(s21_m_sizes[0]))
#define I_SIZES_LEN (sizeof(s21_i_m_sizes) / sizeof(s21_i_m_sizes[0]))

Suite* s21_suite_matrix(void);

TCase* s21_t_case_create_and_remove(void);
TCase* s21_t_case_eq(void);
TCase* s21_t_case_sum(void);
TCase* s21_t_case_sub(void);
TCase* s21_t_case_mult_number(void);
TCase* s21_t_case_mult_matrix(void);
TCase* s21_t_case_transpose(void);
TCase* s21_t_case_calc_complements(void);
TCase* s21_t_case_determinant(void);
TCase* s21_t_case_inverse(void);

#endif