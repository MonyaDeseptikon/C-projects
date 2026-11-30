#include "s21_string.h"

#include <stdarg.h>
#include <stdlib.h>

#include "include/s21_errno.h"
#include "utils/s21_sprintf_utils.h"
#include "utils/s21_sscanf_utils.h"
#include "utils/s21_trim_utils.h"

void* s21_memchr(const void* str, int c, s21_size n) {
  const unsigned char* p = (const unsigned char*)str;
  unsigned char target = (unsigned char)c;
  void* result = S21_NULL;

  for (s21_size i = 0; i < n && result == S21_NULL; i++) {
    if (p[i] == target) {
      result = (void*)(p + i);
    }
  }

  return result;
}

int s21_memcmp(const void* str1, const void* str2, s21_size n) {
  const unsigned char* s1 = (const unsigned char*)str1;
  const unsigned char* s2 = (const unsigned char*)str2;
  int result = 0;

  for (s21_size i = 0; i < n && result == 0; i++) {
    if (s1[i] != s2[i]) {
      result = (int)s1[i] - (int)s2[i];
    }
  }

  return result;
}

void* s21_memcpy(void* dest, const void* src, s21_size n) {
  unsigned char* d = (unsigned char*)dest;
  const unsigned char* s = (const unsigned char*)src;

  for (s21_size i = 0; i < n; i++) {
    d[i] = s[i];
  }

  return dest;
}

void* s21_memset(void* str, int c, s21_size n) {
  unsigned char* p = (unsigned char*)str;

  for (s21_size i = 0; i < n; i++) {
    p[i] = (unsigned char)c;
  }

  return str;
}

char* s21_strncat(char* dest, const char* src, s21_size n) {
  s21_size len = s21_strlen(dest);
  s21_size i = 0;

  while (i < n && src[i] != '\0') {
    dest[i + len] = src[i];
    i++;
  }

  dest[len + i] = '\0';

  return dest;
}

char* s21_strchr(const char* str, int c) {
  char target = (char)c;
  char* result = S21_NULL;
  s21_size i = 0;

  while (result == S21_NULL && str[i] != '\0') {
    if (str[i] == target) {
      result = (char*)(str + i);
    }
    i++;
  }

  if (result == S21_NULL && target == '\0') {
    result = (char*)(str + i);
  }

  return result;
}

int s21_strncmp(const char* str1, const char* str2, s21_size n) {
  int result = 0;
  s21_size i = 0;

  while (i < n && result == 0) {
    unsigned char s1 = (unsigned char)str1[i];
    unsigned char s2 = (unsigned char)str2[i];

    if (s1 != s2) {
      result = (int)s1 - (int)s2;
    } else if (s1 == '\0') {
      i = n + 1;
    }
    i++;
  }

  return result;
}

char* s21_strncpy(char* dest, const char* src, s21_size n) {
  s21_size i = 0;

  while (i < n && src[i] != '\0') {
    dest[i] = src[i];
    i++;
  }

  while (i < n) {
    dest[i] = '\0';
    i++;
  }

  return dest;
}

s21_size s21_strcspn(const char* str1, const char* str2) {
  s21_size i = 0;

  while (str1[i] != '\0' && s21_strchr(str2, str1[i]) == S21_NULL) {
    i++;
  }

  return i;
}

char* s21_strerror(int errnum) {
  static char unknown_msg[S21_MAX_ERR_LEN];
  char* result = S21_NULL;

#if defined(__linux__)
  static const char* errors[] = S21_LINUX_ERRORS;
  const int max_errors_count = S21_LINUX_ERRS_COUNT;
#elif defined(__APPLE__)
  static const char* errors[] = S21_APPLE_ERRORS;
  const int max_errors_count = S21_APPLE_ERRS_COUNT;
#else
  static const char* errors[] = {"Unknown OS error"};
  const int max_errors_count = 1;
#endif

  if (errnum >= 0 && errnum < max_errors_count && errors[errnum] != S21_NULL) {
    result = (char*)errors[errnum];
  } else {
#if defined(__APPLE__)
    s21_sprintf(unknown_msg, "Unknown error: %d", errnum);
#else
    s21_sprintf(unknown_msg, "Unknown error %d", errnum);
#endif
    result = unknown_msg;
  }
  return result;
}

s21_size s21_strlen(const char* str) {
  s21_size length = 0;

  while (str[length] != '\0') {
    length++;
  }

  return length;
}

char* s21_strpbrk(const char* str1, const char* str2) {
  s21_size i = 0;
  char* result = S21_NULL;

  while (str1[i] != '\0' && result == S21_NULL) {
    if (s21_strchr(str2, str1[i]) != S21_NULL) {
      result = (char*)(str1 + i);
    }
    i++;
  }

  return result;
}

char* s21_strrchr(const char* str, int c) {
  char target = (char)c;
  char* result = S21_NULL;
  s21_size i = 0;

  while (str[i] != '\0') {
    if (str[i] == target) {
      result = (char*)(str + i);
    }
    i++;
  }

  if (target == '\0') {
    result = (char*)(str + i);
  }

  return result;
}

char* s21_strstr(const char* haystack, const char* needle) {
  s21_size len = s21_strlen(needle);
  char* result = S21_NULL;

  if (len == 0) {
    result = (char*)haystack;
  } else {
    for (s21_size i = 0; haystack[i] != '\0' && result == S21_NULL; i++) {
      if (s21_strncmp(haystack + i, needle, len) == 0) {
        result = (char*)(haystack + i);
      }
    }
  }

  return result;
}

char* s21_strtok(char* str, const char* delim) {
  static char* saved = S21_NULL;
  char* result = S21_NULL;

  if (str != S21_NULL) {
    saved = str;
  }

  if (saved != S21_NULL) {
    while (*saved != '\0' && s21_strchr(delim, *saved) != S21_NULL) {
      saved++;
    }

    if (*saved == '\0') {
      saved = S21_NULL;
    } else {
      result = saved;

      while (*saved != '\0' && s21_strchr(delim, *saved) == S21_NULL) {
        saved++;
      }

      if (*saved != '\0') {
        *saved = '\0';
        saved++;
      }
    }
  }

  return result;
}

void* s21_to_upper(const char* str) {
  if (str == S21_NULL) {
    return S21_NULL;
  }

  s21_size str_len = s21_strlen(str);
  char* upper_str = (char*)malloc(str_len + 1);

  if (upper_str == S21_NULL) {
    return S21_NULL;
  }

  for (s21_size i = 0; i < str_len; i++) {
    if (str[i] >= 'a' && str[i] <= 'z') {
      upper_str[i] = str[i] - 32;
    } else {
      upper_str[i] = str[i];
    }
  }

  upper_str[str_len] = '\0';

  return upper_str;
}

void* s21_to_lower(const char* str) {
  if (str == S21_NULL) {
    return S21_NULL;
  }

  s21_size str_len = s21_strlen(str);
  char* lower_str = (char*)malloc(str_len + 1);

  if (lower_str == S21_NULL) {
    return S21_NULL;
  }

  for (s21_size i = 0; i < str_len; i++) {
    if (str[i] >= 'A' && str[i] <= 'Z') {
      lower_str[i] = str[i] + 32;
    } else {
      lower_str[i] = str[i];
    }
  }

  lower_str[str_len] = '\0';

  return lower_str;
}

void* s21_insert(const char* src, const char* str, s21_size start_index) {
  if (src == S21_NULL) {
    return S21_NULL;
  }

  const char* str_work = str ? str : "";
  s21_size src_len = s21_strlen(src);
  s21_size str_len = s21_strlen(str_work);

  if (start_index > src_len) {
    return S21_NULL;
  }

  char* new_str = (char*)malloc(src_len + str_len + 1);

  if (new_str == S21_NULL) {
    return S21_NULL;
  }

  s21_size src_index = 0;
  s21_size str_index = 0;

  for (s21_size i = 0; i < (src_len + str_len); i++) {
    if (i >= start_index && i < (start_index + str_len)) {
      new_str[i] = str_work[str_index];
      str_index++;
    } else {
      new_str[i] = src[src_index];
      src_index++;
    }
  }

  new_str[src_len + str_len] = '\0';

  return new_str;
}

void* s21_trim(const char* src, const char* trim_chars) {
  if (src == S21_NULL) {
    return S21_NULL;
  }

  const char* trim_chars_work = trim_chars ? trim_chars : "";
  s21_size src_len = s21_strlen(src);

  if (src_len == 0) {
    char* empty = (char*)malloc(1);
    if (empty != S21_NULL) {
      empty[0] = '\0';
    }
    return empty;
  }

  s21_size left_pos = s21_trim_left_pos(src, trim_chars_work);
  s21_size right_pos = s21_trim_right_pos(src, trim_chars_work, left_pos);
  s21_size new_str_len = right_pos - left_pos + 1;
  char* new_str = (char*)malloc(new_str_len + 1);

  if (new_str == S21_NULL) {
    return S21_NULL;
  }

  for (s21_size i = 0; i < new_str_len; i++) {
    new_str[i] = src[left_pos + i];
  }

  new_str[new_str_len] = '\0';

  return new_str;
}

int s21_sscanf(const char* str, const char* format, ...) {
  va_list args;
  va_start(args, format);

  int result = s21_vsscanf(str, format, &args);

  va_end(args);
  return result;
}

int s21_sprintf(char* str, const char* format, ...) {
  va_list args;
  va_start(args, format);

  char* start_str = str;

  while (*format != '\0') {
    if (*format == '%') {
      format++;
      s21_sprintf_format format_options;
      s21_clear_format(&format_options);
      format = s21_parse_format(format, &format_options, &args);
      str = s21_process_argument(str, start_str, &format_options, &args);
    } else {
      *str++ = *format++;
    }
  }

  *str = '\0';
  va_end(args);

  return (int)(str - start_str);
}
