#include "../s21_string.h"

s21_size s21_trim_left_pos(const char* src, const char* trim_chars_work) {
  s21_size left_pos = 0;
  s21_size index_trim_chars = 0;
  s21_size is_finished = 0;

  while (src[left_pos] && !is_finished) {
    if (src[left_pos] == trim_chars_work[index_trim_chars]) {
      left_pos++;
      index_trim_chars = 0;
    } else if (trim_chars_work[index_trim_chars]) {
      index_trim_chars++;
    } else {
      is_finished = 1;
    }
  }
  return left_pos;
}

s21_size s21_trim_right_pos(const char* src, const char* trim_chars_work,
                            s21_size left_pos) {
  s21_size src_len = s21_strlen(src);
  s21_size right_pos = src_len - 1;
  s21_size index_trim_chars = 0;
  s21_size is_finished = 0;

  while (right_pos >= left_pos && !is_finished) {
    if (src[right_pos] == trim_chars_work[index_trim_chars]) {
      right_pos--;
      index_trim_chars = 0;
    } else if (trim_chars_work[index_trim_chars]) {
      index_trim_chars++;
    } else {
      is_finished = 1;
    }
  }
  return right_pos;
}