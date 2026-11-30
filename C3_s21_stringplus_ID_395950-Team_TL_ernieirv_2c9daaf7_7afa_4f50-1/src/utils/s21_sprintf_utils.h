#ifndef S21_SPRINTF_UTILS_H
#define S21_SPRINTF_UTILS_H

#include <stdarg.h>

#include "../s21_string.h"

#define S21_MAX_ERR_LEN 50

typedef struct {
  int flag_minus;
  int flag_plus;
  int flag_space;
  int flag_hash;
  int flag_zero;
  int width;
  int precision;
  char length;
  char specifier;
} s21_sprintf_format;

void s21_clear_format(s21_sprintf_format* format);
const char* s21_parse_format(const char* format_ptr, s21_sprintf_format* format,
                             va_list* args);
char* s21_process_argument(char* str, const char* start_str,
                           s21_sprintf_format* format, va_list* args);

#endif  // S21_SPRINTF_UTILS_H
