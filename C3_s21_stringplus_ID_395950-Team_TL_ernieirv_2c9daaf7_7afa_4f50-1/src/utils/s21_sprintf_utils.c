#include "s21_sprintf_utils.h"

#include <math.h>

static char s21_get_float_prefix(long double val,
                                 const s21_sprintf_format* format);
static char* s21_set_width(char* str, const char* num_buf, const char* prefix,
                           const s21_sprintf_format* format);
static void s21_unsigned_to_str(unsigned long long val, char* buf,
                                s21_sprintf_format* format);
static void s21_int_to_str(long long val, char* buf,
                           s21_sprintf_format* format);
static void s21_float_to_str(long double val, char* buf,
                             s21_sprintf_format* format);
static void s21_scientific_to_str(long double val, char* buf,
                                  s21_sprintf_format* format);
static void s21_base_to_str(unsigned long long val, char* buf, int base,
                            int uppercase, s21_sprintf_format* format);
static char* s21_format_char(char* str, const s21_sprintf_format* format,
                             va_list* args);
static char* s21_format_float(char* str, s21_sprintf_format* format,
                              va_list* args);
static char* s21_format_shortest(char* str, s21_sprintf_format* format,
                                 va_list* args);
static char* s21_format_int(char* str, s21_sprintf_format* format,
                            va_list* args);
static char* s21_format_scientific(char* str, s21_sprintf_format* format,
                                   va_list* args);
static char* s21_format_octal(char* str, s21_sprintf_format* format,
                              va_list* args);
static char* s21_format_string(char* str, s21_sprintf_format* format,
                               va_list* args);
static char* s21_format_unsigned(char* str, s21_sprintf_format* format,
                                 va_list* args);
static char* s21_format_hex(char* str, s21_sprintf_format* format,
                            va_list* args);
static char* s21_format_pointer(char* str, const s21_sprintf_format* format,
                                va_list* args);
static char* s21_format_count(char* str, const char* start_str,
                              const s21_sprintf_format* format, va_list* args);

static char s21_get_float_prefix(long double val,
                                 const s21_sprintf_format* format) {
  char prefix = '\0';

  if (signbit(val)) {
    prefix = '-';
  } else if (format->flag_plus) {
    prefix = '+';
  } else if (format->flag_space) {
    prefix = ' ';
  }

  return prefix;
}

static char* s21_set_width(char* str, const char* num_buf, const char* prefix,
                           const s21_sprintf_format* format) {
  int num_len = 0;
  while (num_buf[num_len] != '\0') num_len++;

  int prefix_len = 0;
  if (prefix != S21_NULL) {
    while (prefix[prefix_len] != '\0') prefix_len++;
  }

  int total_len = num_len + prefix_len;
  int fill_count = format->width - total_len;

  char fill_char = ' ';
  if (format->flag_zero && !format->flag_minus) {
    if (format->specifier == 'f' || format->specifier == 'e' ||
        format->specifier == 'E' || format->specifier == 'g' ||
        format->specifier == 'G' || format->precision == -1) {
      fill_char = '0';
    }
  }
  if (num_buf[0] == 'n' || num_buf[0] == 'i') {
    fill_char = ' ';
  }

  if (!format->flag_minus && fill_char == ' ') {
    while (fill_count > 0) {
      *str++ = ' ';
      fill_count--;
    }
  }

  if (prefix != S21_NULL) {
    for (int i = 0; i < prefix_len; i++) {
      *str++ = prefix[i];
    }
  }

  if (!format->flag_minus && fill_char == '0') {
    while (fill_count > 0) {
      *str++ = '0';
      fill_count--;
    }
  }

  for (int i = 0; i < num_len; i++) {
    *str++ = num_buf[i];
  }

  if (format->flag_minus) {
    while (fill_count > 0) {
      *str++ = ' ';
      fill_count--;
    }
  }

  return str;
}

static void s21_unsigned_to_str(unsigned long long val, char* buf,
                                s21_sprintf_format* format) {
  char temp[S21_MAX_ERR_LEN];
  int i = 0;

  if (val == 0) {
    if (format->precision != 0) {
      temp[i++] = '0';
    }
  } else {
    while (val > 0) {
      temp[i++] = (val % 10) + '0';
      val /= 10;
    }
  }

  int local_precision = (format->precision == -1) ? 1 : format->precision;
  int idx = 0;
  while (idx < local_precision - i) {
    buf[idx++] = '0';
  }

  while (i > 0) {
    buf[idx++] = temp[--i];
  }

  buf[idx] = '\0';
}

static void s21_int_to_str(long long val, char* buf,
                           s21_sprintf_format* format) {
  char temp[S21_MAX_ERR_LEN];
  int i = 0;

  unsigned long long abs_val = (val < 0) ? -val : val;

  if (abs_val == 0) {
    if (format->precision != 0) {
      temp[i++] = '0';
    }
  } else {
    while (abs_val > 0) {
      temp[i++] = (abs_val % 10) + '0';
      abs_val /= 10;
    }
  }

  int local_precision = (format->precision == -1) ? 1 : format->precision;
  int idx = 0;
  while (idx < local_precision - i) {
    buf[idx++] = '0';
  }

  while (i > 0) {
    buf[idx++] = temp[--i];
  }

  buf[idx] = '\0';
}

static void s21_float_to_str(long double val, char* buf,
                             s21_sprintf_format* format) {
  int precision = (format->precision == -1) ? 6 : format->precision;
  int idx = 0;

  long double abs_val = fabsl(val);

  long double round_offset = 0.5;
  for (int i = 0; i < precision; i++) {
    round_offset /= 10.0;
  }
  abs_val += round_offset;

  long double ipart = 0.0;
  long double fpart = modfl(abs_val, &ipart);
  unsigned long long int_part = (unsigned long long)ipart;

  char temp[S21_MAX_ERR_LEN];
  int i = 0;
  if (int_part == 0) {
    temp[i++] = '0';
  } else {
    while (int_part > 0) {
      temp[i++] = (int_part % 10) + '0';
      int_part /= 10;
    }
  }
  while (i > 0) {
    buf[idx++] = temp[--i];
  }

  if (precision > 0 || format->flag_hash) {
    buf[idx++] = '.';
  }

  for (int p = 0; p < precision; p++) {
    fpart *= 10.0;
    int digit = (int)fpart;
    buf[idx++] = digit + '0';
    fpart -= digit;
  }

  buf[idx] = '\0';
}

static void s21_scientific_to_str(long double val, char* buf,
                                  s21_sprintf_format* format) {
  int precision = (format->precision == -1) ? 6 : format->precision;
  int exponent = 0;
  long double abs_val = fabsl(val);

  if (abs_val > 0.0) {
    while (abs_val >= 10.0) {
      abs_val /= 10.0;
      exponent++;
    }
    while (abs_val < 1.0) {
      abs_val *= 10.0;
      exponent--;
    }
  }

  s21_sprintf_format temp_fmt = *format;
  temp_fmt.precision = precision;

  char mantissa_buf[S21_MAX_ERR_LEN];
  s21_float_to_str(abs_val, mantissa_buf, &temp_fmt);

  int carry_shift = 0;
  if (mantissa_buf[0] == '1' && mantissa_buf[1] == '0') {
    carry_shift = 1;
    exponent++;
  }

  int idx = 0;
  if (carry_shift) {
    buf[idx++] = '1';
    if (precision > 0 || format->flag_hash) {
      buf[idx++] = '.';
    }
    int start_src = (precision > 0 || format->flag_hash) ? 3 : 2;
    while (mantissa_buf[start_src] != '\0') {
      buf[idx++] = mantissa_buf[start_src++];
    }
  } else {
    while (mantissa_buf[idx] != '\0') {
      buf[idx] = mantissa_buf[idx];
      idx++;
    }
  }

  buf[idx++] = format->specifier;
  buf[idx++] = (exponent >= 0) ? '+' : '-';

  int abs_exp = (exponent < 0) ? -exponent : exponent;
  if (abs_exp >= 100) {
    buf[idx++] = (abs_exp / 100) + '0';
    buf[idx++] = ((abs_exp / 10) % 10) + '0';
    buf[idx++] = (abs_exp % 10) + '0';
  } else {
    buf[idx++] = (abs_exp / 10) + '0';
    buf[idx++] = (abs_exp % 10) + '0';
  }
  buf[idx] = '\0';
}

static void s21_base_to_str(unsigned long long val, char* buf, int base,
                            int uppercase, s21_sprintf_format* format) {
  char temp[S21_MAX_ERR_LEN];
  int i = 0;
  const char* digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
  unsigned long long initial_val = val;

  if (val == 0) {
    if (format->precision != 0 ||
        (format->specifier == 'o' && format->flag_hash)) {
      temp[i++] = '0';
    }
  } else {
    while (val > 0) {
      temp[i++] = digits[val % base];
      val /= base;
    }
  }

  int local_precision = (format->precision == -1) ? 1 : format->precision;
  if (format->specifier == 'o' && format->flag_hash && initial_val != 0) {
    if (local_precision <= i) {
      local_precision = i + 1;
    }
  }

  int idx = 0;
  while (idx < local_precision - i) {
    buf[idx++] = '0';
  }

  while (i > 0) {
    buf[idx++] = temp[--i];
  }

  buf[idx] = '\0';
}

static char* s21_format_char(char* str, const s21_sprintf_format* format,
                             va_list* args) {
  char c = (char)va_arg(*args, int);

  int spaces_count = format->width - 1;
  if (!format->flag_minus) {
    while (spaces_count > 0) {
      *str++ = ' ';
      spaces_count--;
    }
  }

  *str++ = c;
  if (format->flag_minus) {
    while (spaces_count > 0) {
      *str++ = ' ';
      spaces_count--;
    }
  }

  return str;
}

static char* s21_format_int(char* str, s21_sprintf_format* format,
                            va_list* args) {
  long long val;

  if (format->length == 'l')
    val = va_arg(*args, long);
  else if (format->length == 'h')
    val = (short)va_arg(*args, int);
  else
    val = va_arg(*args, int);

  char num_buf[S21_MAX_ERR_LEN];
  s21_int_to_str(val, num_buf, format);

  char prefix_buf[2] = {0};
  if (val < 0)
    prefix_buf[0] = '-';
  else if (format->flag_plus)
    prefix_buf[0] = '+';
  else if (format->flag_space)
    prefix_buf[0] = ' ';

  return s21_set_width(str, num_buf, prefix_buf[0] ? prefix_buf : S21_NULL,
                       format);
}

static char* s21_format_scientific(char* str, s21_sprintf_format* format,
                                   va_list* args) {
  long double val;
  if (format->length == 'L') {
    val = va_arg(*args, long double);
  } else {
    val = va_arg(*args, double);
  }

  char num_buf[S21_MAX_ERR_LEN * 2] = {0};

  if (isnan(val)) {
    if (format->specifier == 'E') {
      num_buf[0] = 'N';
      num_buf[1] = 'A';
      num_buf[2] = 'N';
    } else {
      num_buf[0] = 'n';
      num_buf[1] = 'a';
      num_buf[2] = 'n';
    }
    num_buf[3] = '\0';
  } else if (val > 1e308L || val < -1e308L) {
    if (format->specifier == 'E') {
      num_buf[0] = 'I';
      num_buf[1] = 'N';
      num_buf[2] = 'F';
    } else {
      num_buf[0] = 'i';
      num_buf[1] = 'n';
      num_buf[2] = 'f';
    }
    num_buf[3] = '\0';
  } else {
    s21_scientific_to_str(val, num_buf, format);
  }

  char prefix_buf[2] = {0};
  prefix_buf[0] = s21_get_float_prefix(val, format);
  prefix_buf[1] = '\0';

  return s21_set_width(str, num_buf, prefix_buf, format);
}

static char* s21_format_float(char* str, s21_sprintf_format* format,
                              va_list* args) {
  long double val;
  if (format->length == 'L') {
    val = va_arg(*args, long double);
  } else {
    val = va_arg(*args, double);
  }

  char num_buf[S21_MAX_ERR_LEN * 2] = {0};

  if (isnan(val)) {
    num_buf[0] = 'n';
    num_buf[1] = 'a';
    num_buf[2] = 'n';
    num_buf[3] = '\0';
  } else if (val > 1e308L || val < -1e308L) {
    num_buf[0] = 'i';
    num_buf[1] = 'n';
    num_buf[2] = 'f';
    num_buf[3] = '\0';
  } else {
    s21_float_to_str(val, num_buf, format);
  }

  char prefix_buf[2] = {0};
  prefix_buf[0] = s21_get_float_prefix(val, format);
  prefix_buf[1] = '\0';

  return s21_set_width(str, num_buf, prefix_buf, format);
}

static char* s21_format_shortest(char* str, s21_sprintf_format* format,
                                 va_list* args) {
  long double val;
  if (format->length == 'L') {
    val = va_arg(*args, long double);
  } else {
    val = va_arg(*args, double);
  }
  char num_buf[S21_MAX_ERR_LEN * 2] = {0};

  if (isnan(val)) {
    if (format->specifier == 'G') {
      num_buf[0] = 'N';
      num_buf[1] = 'A';
      num_buf[2] = 'N';
    } else {
      num_buf[0] = 'n';
      num_buf[1] = 'a';
      num_buf[2] = 'n';
    }
    num_buf[3] = '\0';
  } else if (val > 1e308L || val < -1e308L) {
    if (format->specifier == 'G') {
      num_buf[0] = 'I';
      num_buf[1] = 'N';
      num_buf[2] = 'F';
    } else {
      num_buf[0] = 'i';
      num_buf[1] = 'n';
      num_buf[2] = 'f';
    }
    num_buf[3] = '\0';
  } else {
    long double abs_val = fabsl(val);

    int precision = (format->precision == -1) ? 6 : format->precision;
    if (precision == 0) precision = 1;

    int exponent = 0;
    if (abs_val > 0.0) {
      long double temp = abs_val;
      while (temp >= 10.0) {
        temp /= 10.0;
        exponent++;
      }
      while (temp < 1.0) {
        temp *= 10.0;
        exponent--;
      }
    }

    s21_sprintf_format target_format = *format;

    if (exponent < -4 || exponent >= precision) {
      target_format.specifier = (format->specifier == 'g') ? 'e' : 'E';
      target_format.precision = precision - 1;
      s21_scientific_to_str(val, num_buf, &target_format);
    } else {
      target_format.specifier = 'f';
      target_format.precision = precision - 1 - exponent;
      s21_float_to_str(val, num_buf, &target_format);
    }

    if (!format->flag_hash) {
      int len = 0;
      while (num_buf[len] != '\0') len++;

      int exp_idx = -1;
      for (int i = 0; i < len; i++) {
        if (num_buf[i] == 'e' || num_buf[i] == 'E') {
          exp_idx = i;
          break;
        }
      }

      char exp_tail[10] = {0};
      if (exp_idx != -1) {
        int t = 0;
        for (int i = exp_idx; i < len; i++) exp_tail[t++] = num_buf[i];
        len = exp_idx;
      }

      int has_dot = 0;
      for (int i = 0; i < len; i++) {
        if (num_buf[i] == '.') has_dot = 1;
      }

      if (has_dot) {
        while (len > 0 && num_buf[len - 1] == '0') len--;
        if (len > 0 && num_buf[len - 1] == '.') len--;
        num_buf[len] = '\0';
      }

      if (exp_idx != -1) {
        int t = 0;
        while (exp_tail[t] != '\0') num_buf[len++] = exp_tail[t++];
        num_buf[len] = '\0';
      }
    }
  }

  char prefix_buf[2] = {0};
  prefix_buf[0] = s21_get_float_prefix(val, format);
  prefix_buf[1] = '\0';

  return s21_set_width(str, num_buf, prefix_buf, format);
}

static char* s21_format_octal(char* str, s21_sprintf_format* format,
                              va_list* args) {
  unsigned long long val;
  if (format->length == 'l')
    val = va_arg(*args, unsigned long);
  else if (format->length == 'h')
    val = (unsigned short)va_arg(*args, unsigned int);
  else
    val = va_arg(*args, unsigned int);

  char num_buf[S21_MAX_ERR_LEN];
  s21_base_to_str(val, num_buf, 8, 0, format);

  return s21_set_width(str, num_buf, S21_NULL, format);
}

static char* s21_format_string(char* str, s21_sprintf_format* format,
                               va_list* args) {
  const char* s = va_arg(*args, char*);

  if (s == S21_NULL) {
    s = "(null)";
  }

  int actual_length = (int)s21_strlen(s);
  int print_len = (format->precision != -1 && format->precision < actual_length)
                      ? format->precision
                      : actual_length;
  int spaces_count = format->width - print_len;

  if (!format->flag_minus) {
    while (spaces_count > 0) {
      *str++ = ' ';
      spaces_count--;
    }
  }

  for (int i = 0; i < print_len; i++) {
    *str++ = s[i];
  }

  if (format->flag_minus) {
    while (spaces_count > 0) {
      *str++ = ' ';
      spaces_count--;
    }
  }

  return str;
}

static char* s21_format_unsigned(char* str, s21_sprintf_format* format,
                                 va_list* args) {
  unsigned long long val;

  if (format->length == 'l')
    val = va_arg(*args, unsigned long);
  else if (format->length == 'h')
    val = (unsigned short)va_arg(*args, unsigned int);
  else
    val = va_arg(*args, unsigned int);

  char num_buf[S21_MAX_ERR_LEN];
  s21_unsigned_to_str(val, num_buf, format);

  return s21_set_width(str, num_buf, S21_NULL, format);
}

static char* s21_format_hex(char* str, s21_sprintf_format* format,
                            va_list* args) {
  unsigned long long val;
  if (format->length == 'l')
    val = va_arg(*args, unsigned long);
  else if (format->length == 'h')
    val = (unsigned short)va_arg(*args, unsigned int);
  else
    val = va_arg(*args, unsigned int);

  char num_buf[S21_MAX_ERR_LEN];
  int uppercase = (format->specifier == 'X') ? 1 : 0;
  s21_base_to_str(val, num_buf, 16, uppercase, format);

  char prefix_buf[3] = {0};
  if (format->flag_hash && val != 0) {
    prefix_buf[0] = '0';
    prefix_buf[1] = uppercase ? 'X' : 'x';
  }

  return s21_set_width(str, num_buf, prefix_buf[0] ? prefix_buf : S21_NULL,
                       format);
}

static char* s21_format_pointer(char* str, const s21_sprintf_format* format,
                                va_list* args) {
  const void* ptr = va_arg(*args, void*);

  char num_buf[S21_MAX_ERR_LEN] = {0};
  const char* prefix = S21_NULL;

  s21_sprintf_format ptr_format = *format;
  ptr_format.precision = -1;
  ptr_format.flag_hash = 0;
  ptr_format.flag_plus = 0;
  ptr_format.flag_space = 0;
  ptr_format.flag_zero = 0;

  if (ptr == S21_NULL) {
#if defined(__linux__)
    num_buf[0] = '(';
    num_buf[1] = 'n';
    num_buf[2] = 'i';
    num_buf[3] = 'l';
    num_buf[4] = ')';
    num_buf[5] = '\0';
    prefix = S21_NULL;
#elif defined(__APPLE__)
    num_buf[0] = '0';
    num_buf[1] = '\0';
    prefix = "0x";
#else
    num_buf[0] = '0';
    num_buf[1] = '\0';
    prefix = "0x";
#endif
  } else {
    unsigned long long addr_val = (unsigned long long)ptr;

    s21_base_to_str(addr_val, num_buf, 16, 0, &ptr_format);
    prefix = "0x";
  }

  return s21_set_width(str, num_buf, prefix, &ptr_format);
}

static char* s21_format_count(char* str, const char* start_str,
                              const s21_sprintf_format* format, va_list* args) {
  long long count = (long long)(str - start_str);

  if (format->length == 'l') {
    long* ptr = va_arg(*args, long*);
    if (ptr != S21_NULL) *ptr = (long)count;
  } else if (format->length == 'h') {
    short* ptr = va_arg(*args, short*);
    if (ptr != S21_NULL) *ptr = (short)count;
  } else {
    int* ptr = va_arg(*args, int*);
    if (ptr != S21_NULL) *ptr = (int)count;
  }

  return str;
}

void s21_clear_format(s21_sprintf_format* format) {
  format->flag_minus = 0;
  format->flag_plus = 0;
  format->flag_space = 0;
  format->flag_hash = 0;
  format->flag_zero = 0;
  format->width = 0;
  format->precision = -1;
  format->length = 0;
  format->specifier = 0;
}

const char* s21_parse_format(const char* format_ptr, s21_sprintf_format* format,
                             va_list* args) {
  int parsing_flags = 1;
  while (parsing_flags) {
    switch (*format_ptr) {
      case '-':
        format->flag_minus = 1;
        format_ptr++;
        break;
      case '+':
        format->flag_plus = 1;
        format_ptr++;
        break;
      case ' ':
        format->flag_space = 1;
        format_ptr++;
        break;
      case '#':
        format->flag_hash = 1;
        format_ptr++;
        break;
      case '0':
        format->flag_zero = 1;
        format_ptr++;
        break;
      default:
        parsing_flags = 0;
        break;
    }
  }

  if (*format_ptr == '*') {
    format->width = va_arg(*args, int);
    if (format->width < 0) {
      format->flag_minus = 1;
      format->width = -format->width;
    }
    format_ptr++;
  } else if (*format_ptr >= '0' && *format_ptr <= '9') {
    format->width = 0;
    while (*format_ptr >= '0' && *format_ptr <= '9') {
      format->width = format->width * 10 + (*format_ptr - '0');
      format_ptr++;
    }
  }

  if (*format_ptr == '.') {
    format_ptr++;
    if (*format_ptr == '*') {
      format->precision = va_arg(*args, int);
      if (format->precision < 0) {
        format->precision = -1;
      }
      format_ptr++;
    } else if (*format_ptr >= '0' && *format_ptr <= '9') {
      format->precision = 0;
      while (*format_ptr >= '0' && *format_ptr <= '9') {
        format->precision = format->precision * 10 + (*format_ptr - '0');
        format_ptr++;
      }
    } else {
      format->precision = 0;
    }
  }

  if (*format_ptr == 'h' || *format_ptr == 'l' || *format_ptr == 'L') {
    format->length = *format_ptr;
    format_ptr++;
  }

  format->specifier = *format_ptr;
  if (*format_ptr != '\0') {
    format_ptr++;
  }

  return format_ptr;
}

char* s21_process_argument(char* str, const char* start_str,
                           s21_sprintf_format* format, va_list* args) {
  switch (format->specifier) {
    case '%':
      format->width = 0;
      format->flag_zero = 0;
      format->flag_minus = 0;
      const char num_buf[2] = "%";
      str = s21_set_width(str, num_buf, S21_NULL, format);
      break;
    case 'c':
      str = s21_format_char(str, format, args);
      break;
    case 'd':
    case 'i':
      str = s21_format_int(str, format, args);
      break;
    case 'e':
    case 'E':
      str = s21_format_scientific(str, format, args);
      break;
    case 'f':
      str = s21_format_float(str, format, args);
      break;
    case 'g':
    case 'G':
      str = s21_format_shortest(str, format, args);
      break;
    case 'o':
      str = s21_format_octal(str, format, args);
      break;
    case 's':
      str = s21_format_string(str, format, args);
      break;
    case 'u':
      str = s21_format_unsigned(str, format, args);
      break;
    case 'x':
    case 'X':
      str = s21_format_hex(str, format, args);
      break;
    case 'p':
      str = s21_format_pointer(str, format, args);
      break;
    case 'n':
      str = s21_format_count(str, start_str, format, args);
      break;
    default:
      break;
  }

  return str;
}