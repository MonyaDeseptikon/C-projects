#include "s21_sscanf_utils.h"

#include <stdint.h>
#include <stdlib.h>

#include "../s21_string.h"

typedef struct {
  int suppress;
  int width;
  char length;
  char specifier;
} s21_scan_format;

typedef enum {
  S21_SCAN_OK,
  S21_SCAN_MATCH_FAILURE,
  S21_SCAN_INPUT_FAILURE
} s21_scan_result;

static int s21_is_space(char symbol) {
  return symbol == ' ' || symbol == '\t' || symbol == '\n' || symbol == '\r' ||
         symbol == '\f' || symbol == '\v';
}

static int s21_is_digit(char symbol) { return symbol >= '0' && symbol <= '9'; }

static char s21_to_lower_char(char symbol) {
  if (symbol >= 'A' && symbol <= 'Z') {
    symbol = (char)(symbol - 'A' + 'a');
  }
  return symbol;
}

static int s21_digit_value(char symbol) {
  int value = -1;

  if (symbol >= '0' && symbol <= '9') {
    value = symbol - '0';
  } else if (symbol >= 'a' && symbol <= 'f') {
    value = symbol - 'a' + 10;
  } else if (symbol >= 'A' && symbol <= 'F') {
    value = symbol - 'A' + 10;
  }

  return value;
}

static int s21_in_field(int position, int width) {
  return width == 0 || position < width;
}

static const char* s21_skip_spaces(const char* input) {
  while (s21_is_space(*input)) {
    input++;
  }
  return input;
}

static const char* s21_parse_scan_format(const char* format,
                                         s21_scan_format* options) {
  options->suppress = 0;
  options->width = 0;
  options->length = '\0';
  options->specifier = '\0';

  if (*format == '*') {
    options->suppress = 1;
    format++;
  }

  while (s21_is_digit(*format)) {
    options->width = options->width * 10 + (*format - '0');
    format++;
  }

  if (*format == 'h' || *format == 'l' || *format == 'L') {
    options->length = *format;
    format++;
  }

  options->specifier = *format;
  if (*format != '\0') {
    format++;
  }

  return format;
}

static int s21_match_word(const char* input, int position, int width,
                          const char* word) {
  int matches = 1;
  int index = 0;

  while (matches && word[index] != '\0') {
    if (!s21_in_field(position + index, width) ||
        input[position + index] == '\0' ||
        s21_to_lower_char(input[position + index]) != word[index]) {
      matches = 0;
    }
    index++;
  }

  return matches;
}

static int s21_parse_integer(const char* input, int width, int requested_base,
                             unsigned long long* value, int* negative) {
  int position = 0;
  int digits = 0;
  int base = requested_base;
  unsigned long long result = 0;

  *negative = 0;
  if (s21_in_field(position, width) &&
      (input[position] == '+' || input[position] == '-')) {
    *negative = input[position] == '-';
    position++;
  }

  if ((base == 0 || base == 16) && s21_in_field(position + 2, width) &&
      input[position] == '0' && s21_to_lower_char(input[position + 1]) == 'x' &&
      s21_digit_value(input[position + 2]) >= 0) {
    base = 16;
    position += 2;
  } else if (base == 0) {
    base = input[position] == '0' ? 8 : 10;
  }

  int digit = s21_digit_value(input[position]);
  while (s21_in_field(position, width) && digit >= 0 && digit < base) {
    result = result * (unsigned int)base + (unsigned int)digit;
    position++;
    digits++;
    digit = s21_digit_value(input[position]);
  }

  if (digits == 0) {
    position = 0;
  } else {
    *value = result;
  }

  return position;
}

static int s21_parse_special_float(const char* input, int position, int width) {
  int consumed = 0;

  if (s21_match_word(input, position, width, "inf")) {
    consumed = 3;
    if (s21_match_word(input, position + consumed, width, "inity")) {
      consumed += 5;
    }
  } else if (s21_match_word(input, position, width, "nan")) {
    consumed = 3;
    int payload = position + consumed;
    if (s21_in_field(payload, width) && input[payload] == '(') {
      int end = payload + 1;
      while (s21_in_field(end, width) && input[end] != '\0' &&
             input[end] != ')') {
        end++;
      }
      if (s21_in_field(end, width) && input[end] == ')') {
        consumed = end - position + 1;
      }
    }
  }

  return consumed;
}

static int s21_parse_float(const char* input, int width) {
  int position = 0;
  int digits = 0;

  if (s21_in_field(position, width) &&
      (input[position] == '+' || input[position] == '-')) {
    position++;
  }

  int special = s21_parse_special_float(input, position, width);
  if (special > 0) {
    position += special;
  } else {
    while (s21_in_field(position, width) && s21_is_digit(input[position])) {
      position++;
      digits++;
    }

    if (s21_in_field(position, width) && input[position] == '.') {
      position++;
      while (s21_in_field(position, width) && s21_is_digit(input[position])) {
        position++;
        digits++;
      }
    }

    if (digits > 0 && s21_in_field(position, width) &&
        s21_to_lower_char(input[position]) == 'e') {
      int exponent_position = position + 1;
      int exponent_digits = 0;

      if (s21_in_field(exponent_position, width) &&
          (input[exponent_position] == '+' ||
           input[exponent_position] == '-')) {
        exponent_position++;
      }
      while (s21_in_field(exponent_position, width) &&
             s21_is_digit(input[exponent_position])) {
        exponent_position++;
        exponent_digits++;
      }
      if (exponent_digits > 0) {
        position = exponent_position;
      }
    }
  }

  if (digits == 0 && special == 0) {
    position = 0;
  }

  return position;
}

static void s21_store_signed(va_list* args, char length,
                             unsigned long long value, int negative) {
  unsigned long long converted = negative ? 0ULL - value : value;

  if (length == 'h') {
    *va_arg(*args, short*) = (short)converted;
  } else if (length == 'l') {
    *va_arg(*args, long*) = (long)converted;
  } else {
    *va_arg(*args, int*) = (int)converted;
  }
}

static void s21_store_unsigned(va_list* args, char length,
                               unsigned long long value, int negative) {
  unsigned long long converted = negative ? 0ULL - value : value;

  if (length == 'h') {
    *va_arg(*args, unsigned short*) = (unsigned short)converted;
  } else if (length == 'l') {
    *va_arg(*args, unsigned long*) = (unsigned long)converted;
  } else {
    *va_arg(*args, unsigned int*) = (unsigned int)converted;
  }
}

static void s21_store_float(va_list* args, char length, long double value) {
  if (length == 'L') {
    *va_arg(*args, long double*) = value;
  } else if (length == 'l') {
    *va_arg(*args, double*) = (double)value;
  } else {
    *va_arg(*args, float*) = (float)value;
  }
}

static void s21_store_count(va_list* args, char length, int count) {
  if (length == 'h') {
    *va_arg(*args, short*) = (short)count;
  } else if (length == 'l') {
    *va_arg(*args, long*) = (long)count;
  } else {
    *va_arg(*args, int*) = count;
  }
}

static s21_scan_result s21_scan_integer(const char** input,
                                        const s21_scan_format* options,
                                        va_list* args) {
  int base = 10;
  int negative = 0;
  unsigned long long value = 0;
  const char* start = s21_skip_spaces(*input);

  if (options->specifier == 'i') {
    base = 0;
  } else if (options->specifier == 'o') {
    base = 8;
  } else if (options->specifier == 'x' || options->specifier == 'X') {
    base = 16;
  }

  int consumed =
      s21_parse_integer(start, options->width, base, &value, &negative);
  s21_scan_result result = S21_SCAN_OK;

  if (consumed == 0) {
    result = *start == '\0' ? S21_SCAN_INPUT_FAILURE : S21_SCAN_MATCH_FAILURE;
  } else {
    *input = start + consumed;
    if (!options->suppress) {
      if (options->specifier == 'd' || options->specifier == 'i') {
        s21_store_signed(args, options->length, value, negative);
      } else {
        s21_store_unsigned(args, options->length, value, negative);
      }
    }
  }

  return result;
}

static s21_scan_result s21_scan_float(const char** input,
                                      const s21_scan_format* options,
                                      va_list* args) {
  const char* start = s21_skip_spaces(*input);
  int consumed = s21_parse_float(start, options->width);
  s21_scan_result result = S21_SCAN_OK;

  if (consumed == 0) {
    result = *start == '\0' ? S21_SCAN_INPUT_FAILURE : S21_SCAN_MATCH_FAILURE;
  } else {
    char number[consumed + 1];
    for (int i = 0; i < consumed; i++) {
      number[i] = start[i];
    }
    number[consumed] = '\0';
    long double value = strtold(number, S21_NULL);
    *input = start + consumed;
    if (!options->suppress) {
      s21_store_float(args, options->length, value);
    }
  }

  return result;
}

static s21_scan_result s21_scan_string(const char** input,
                                       const s21_scan_format* options,
                                       va_list* args) {
  const char* start = s21_skip_spaces(*input);
  int length = 0;

  while (s21_in_field(length, options->width) && start[length] != '\0' &&
         !s21_is_space(start[length])) {
    length++;
  }

  s21_scan_result result = S21_SCAN_OK;
  if (length == 0) {
    result = *start == '\0' ? S21_SCAN_INPUT_FAILURE : S21_SCAN_MATCH_FAILURE;
  } else {
    if (!options->suppress) {
      char* destination = va_arg(*args, char*);
      for (int i = 0; i < length; i++) {
        destination[i] = start[i];
      }
      destination[length] = '\0';
    }
    *input = start + length;
  }

  return result;
}

static s21_scan_result s21_scan_characters(const char** input,
                                           const s21_scan_format* options,
                                           va_list* args) {
  int width = options->width == 0 ? 1 : options->width;
  int available = 0;

  while (available < width && (*input)[available] != '\0') {
    available++;
  }

  s21_scan_result result = S21_SCAN_OK;
  if (available == 0) {
    result = S21_SCAN_INPUT_FAILURE;
  } else {
    if (!options->suppress) {
      char* destination = va_arg(*args, char*);
      for (int i = 0; i < available; i++) {
        destination[i] = (*input)[i];
      }
    }
    *input += available;
  }

  return result;
}

static s21_scan_result s21_scan_pointer(const char** input,
                                        const s21_scan_format* options,
                                        va_list* args) {
  const char* start = s21_skip_spaces(*input);
  int negative = 0;
  unsigned long long value = 0;
  int consumed = 0;

  if (s21_match_word(start, 0, options->width, "(nil)")) {
    consumed = 5;
  } else {
    consumed = s21_parse_integer(start, options->width, 16, &value, &negative);
    if (negative) {
      value = 0ULL - value;
    }
  }

  s21_scan_result result = S21_SCAN_OK;
  if (consumed == 0) {
    result = *start == '\0' ? S21_SCAN_INPUT_FAILURE : S21_SCAN_MATCH_FAILURE;
  } else {
    *input = start + consumed;
    if (!options->suppress) {
      *va_arg(*args, void**) = (void*)(uintptr_t)value;
    }
  }

  return result;
}

static int s21_is_integer_specifier(char specifier) {
  return specifier == 'd' || specifier == 'i' || specifier == 'o' ||
         specifier == 'u' || specifier == 'x' || specifier == 'X';
}

static int s21_is_float_specifier(char specifier) {
  return specifier == 'e' || specifier == 'E' || specifier == 'f' ||
         specifier == 'g' || specifier == 'G';
}

static s21_scan_result s21_process_conversion(const char** input,
                                              const char* input_start,
                                              const s21_scan_format* options,
                                              va_list* args, int* assigned) {
  s21_scan_result result = S21_SCAN_MATCH_FAILURE;

  if (s21_is_integer_specifier(options->specifier)) {
    result = s21_scan_integer(input, options, args);
  } else if (s21_is_float_specifier(options->specifier)) {
    result = s21_scan_float(input, options, args);
  } else if (options->specifier == 's') {
    result = s21_scan_string(input, options, args);
  } else if (options->specifier == 'c') {
    result = s21_scan_characters(input, options, args);
  } else if (options->specifier == 'p') {
    result = s21_scan_pointer(input, options, args);
  } else if (options->specifier == 'n') {
    result = S21_SCAN_OK;
    if (!options->suppress) {
      s21_store_count(args, options->length, (int)(*input - input_start));
    }
  }

  if (result == S21_SCAN_OK && !options->suppress &&
      options->specifier != 'n') {
    (*assigned)++;
  }

  return result;
}

int s21_vsscanf(const char* str, const char* format, va_list* args) {
  const char* input = str;
  int assigned = 0;
  s21_scan_result result = S21_SCAN_OK;

  if (str == S21_NULL || format == S21_NULL) {
    result = S21_SCAN_INPUT_FAILURE;
  }

  while (result == S21_SCAN_OK && *format != '\0') {
    if (s21_is_space(*format)) {
      while (s21_is_space(*format)) {
        format++;
      }
      input = s21_skip_spaces(input);
    } else if (*format != '%') {
      if (*input == *format) {
        input++;
        format++;
      } else {
        result =
            *input == '\0' ? S21_SCAN_INPUT_FAILURE : S21_SCAN_MATCH_FAILURE;
      }
    } else {
      format++;
      if (*format == '%') {
        if (*input == '%') {
          input++;
          format++;
        } else {
          result =
              *input == '\0' ? S21_SCAN_INPUT_FAILURE : S21_SCAN_MATCH_FAILURE;
        }
      } else {
        s21_scan_format options;
        format = s21_parse_scan_format(format, &options);
        result = s21_process_conversion(&input, str, &options, args, &assigned);
      }
    }
  }

  if (result == S21_SCAN_INPUT_FAILURE && assigned == 0) {
    assigned = -1;
  }

  return assigned;
}
