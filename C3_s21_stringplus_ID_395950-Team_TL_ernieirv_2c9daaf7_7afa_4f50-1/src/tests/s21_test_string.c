#include "s21_test_string.h"

#include <stdlib.h>
#include <string.h>

#define BUF 128

START_TEST(test_memchr_basic) {
  const char* s = "hello world";
  ck_assert_ptr_eq(s21_memchr(s, 'o', 11), memchr(s, 'o', 11));
  ck_assert_ptr_eq(s21_memchr(s, 'h', 11), memchr(s, 'h', 11));
  ck_assert_ptr_eq(s21_memchr(s, 'd', 11), memchr(s, 'd', 11));
}
END_TEST

START_TEST(test_memchr_not_found) {
  const char* s = "hello world";
  ck_assert_ptr_eq(s21_memchr(s, 'z', 11), memchr(s, 'z', 11));
  ck_assert_ptr_eq(s21_memchr(s, 'Q', 11), memchr(s, 'Q', 11));
}
END_TEST

START_TEST(test_memchr_limit) {
  const char* s = "hello world";
  ck_assert_ptr_eq(s21_memchr(s, 'o', 3), memchr(s, 'o', 3));
  ck_assert_ptr_eq(s21_memchr(s, 'w', 5), memchr(s, 'w', 5));
  ck_assert_ptr_eq(s21_memchr(s, 'h', 0), memchr(s, 'h', 0));
  ck_assert_ptr_eq(s21_memchr(s, 'h', 1), memchr(s, 'h', 1));
}
END_TEST

START_TEST(test_memchr_binary) {
  unsigned char data[8] = {0, 200, 255, 128, 200, 7, 0, 42};
  ck_assert_ptr_eq(s21_memchr(data, 200, 8), memchr(data, 200, 8));
  ck_assert_ptr_eq(s21_memchr(data, 255, 8), memchr(data, 255, 8));
  ck_assert_ptr_eq(s21_memchr(data, 0, 8), memchr(data, 0, 8));
  ck_assert_ptr_eq(s21_memchr(data, 42, 8), memchr(data, 42, 8));
  int nums[5] = {1, 2, 3, 4, 5};
  ck_assert_ptr_eq(s21_memchr(nums, 3, sizeof(nums)),
                   memchr(nums, 3, sizeof(nums)));
}
END_TEST

START_TEST(test_memcmp_equal) {
  ck_assert_int_eq(s21_memcmp("abc", "abc", 3), memcmp("abc", "abc", 3));
  ck_assert_int_eq(s21_memcmp("", "", 0), memcmp("", "", 0));
  ck_assert_int_eq(s21_memcmp("abcdef", "abcxyz", 3),
                   memcmp("abcdef", "abcxyz", 3));
}
END_TEST

START_TEST(test_memcmp_different) {
  ck_assert_int_lt(s21_memcmp("abc", "abd", 3), 0);
  ck_assert_int_gt(s21_memcmp("abd", "abc", 3), 0);
  ck_assert_int_lt(s21_memcmp("Xbc", "abc", 3), 0);
  ck_assert_int_gt(s21_memcmp("abX", "abA", 3), 0);
}
END_TEST

START_TEST(test_memcmp_unsigned) {
  unsigned char a[4] = {200, 1, 2, 3};
  unsigned char b[4] = {100, 1, 2, 3};
  ck_assert_int_gt(s21_memcmp(a, b, 4), 0);
  ck_assert_int_lt(s21_memcmp(b, a, 4), 0);
  unsigned char c[2] = {255, 0};
  unsigned char d[2] = {1, 0};
  ck_assert_int_gt(s21_memcmp(c, d, 2), 0);
}
END_TEST

START_TEST(test_memcmp_zeros) {
  unsigned char a[5] = {1, 0, 2, 0, 3};
  unsigned char b[5] = {1, 0, 2, 0, 4};
  ck_assert_int_lt(s21_memcmp(a, b, 5), 0);
  ck_assert_int_eq(s21_memcmp(a, b, 4), memcmp(a, b, 4));
  int x[3] = {1, 2, 3};
  int y[3] = {1, 2, 4};
  ck_assert_int_lt(s21_memcmp(x, y, sizeof(x)), 0);
}
END_TEST

START_TEST(test_memcpy_basic) {
  char mine[BUF], orig[BUF];
  memset(mine, '-', BUF);
  memset(orig, '-', BUF);
  ck_assert_ptr_eq(s21_memcpy(mine, "hello", 5), mine);
  memcpy(orig, "hello", 5);
  ck_assert_mem_eq(mine, orig, BUF);
}
END_TEST

START_TEST(test_memcpy_edge) {
  char mine[BUF], orig[BUF];
  memset(mine, '-', BUF);
  memset(orig, '-', BUF);
  s21_memcpy(mine, "xyz", 0);
  memcpy(orig, "xyz", 0);
  ck_assert_mem_eq(mine, orig, BUF);

  memset(mine, '-', BUF);
  memset(orig, '-', BUF);
  s21_memcpy(mine, "Q", 1);
  memcpy(orig, "Q", 1);
  ck_assert_mem_eq(mine, orig, BUF);

  memset(mine, '-', BUF);
  memset(orig, '-', BUF);
  s21_memcpy(mine + 10, "ABC", 3);
  memcpy(orig + 10, "ABC", 3);
  ck_assert_mem_eq(mine, orig, BUF);
}
END_TEST

START_TEST(test_memcpy_types) {
  unsigned char raw[8] = {0, 255, 128, 1, 254, 127, 200, 0};
  char mine[BUF], orig[BUF];
  memset(mine, 0, BUF);
  memset(orig, 0, BUF);
  s21_memcpy(mine, raw, 8);
  memcpy(orig, raw, 8);
  ck_assert_mem_eq(mine, orig, BUF);

  int src[10];
  for (int i = 0; i < 10; i++) src[i] = i * 1000000;
  int a[10], b[10];
  s21_memcpy(a, src, sizeof(src));
  memcpy(b, src, sizeof(src));
  ck_assert_mem_eq(a, b, sizeof(a));
}
END_TEST

START_TEST(test_memset_basic) {
  char mine[BUF], orig[BUF];
  memset(mine, 'Z', BUF);
  memset(orig, 'Z', BUF);
  ck_assert_ptr_eq(s21_memset(mine, 'A', 10), mine);
  memset(orig, 'A', 10);
  ck_assert_mem_eq(mine, orig, BUF);
}
END_TEST

START_TEST(test_memset_edge) {
  char mine[BUF], orig[BUF];
  memset(mine, 'Z', BUF);
  memset(orig, 'Z', BUF);
  s21_memset(mine, 'X', 0);
  ck_assert_mem_eq(mine, orig, BUF);

  memset(mine, 'Z', BUF);
  memset(orig, 'Z', BUF);
  s21_memset(mine, 0, BUF);
  memset(orig, 0, BUF);
  ck_assert_mem_eq(mine, orig, BUF);

  memset(mine, 0, BUF);
  memset(orig, 0, BUF);
  s21_memset(mine, 255, 20);
  memset(orig, 255, 20);
  ck_assert_mem_eq(mine, orig, BUF);

  memset(mine, 0, BUF);
  memset(orig, 0, BUF);
  s21_memset(mine, -1, 20);
  memset(orig, -1, 20);
  ck_assert_mem_eq(mine, orig, BUF);
}
END_TEST

START_TEST(test_strncat_basic) {
  char mine[BUF], orig[BUF];
  memset(mine, '-', BUF);
  memset(orig, '-', BUF);
  strcpy(mine, "abc");
  strcpy(orig, "abc");
  ck_assert_ptr_eq(s21_strncat(mine, "XYZW", 2), mine);
  strncat(orig, "XYZW", 2);
  ck_assert_mem_eq(mine, orig, BUF);
}
END_TEST

START_TEST(test_strncat_edge) {
  char mine[BUF], orig[BUF];

  memset(mine, '-', BUF);
  memset(orig, '-', BUF);
  strcpy(mine, "abc");
  strcpy(orig, "abc");
  s21_strncat(mine, "XY", 10);
  strncat(orig, "XY", 10);
  ck_assert_mem_eq(mine, orig, BUF);

  memset(mine, '-', BUF);
  memset(orig, '-', BUF);
  strcpy(mine, "abc");
  strcpy(orig, "abc");
  s21_strncat(mine, "XY", 0);
  strncat(orig, "XY", 0);
  ck_assert_mem_eq(mine, orig, BUF);

  memset(mine, '-', BUF);
  memset(orig, '-', BUF);
  strcpy(mine, "");
  strcpy(orig, "");
  s21_strncat(mine, "XY", 5);
  strncat(orig, "XY", 5);
  ck_assert_mem_eq(mine, orig, BUF);

  memset(mine, '-', BUF);
  memset(orig, '-', BUF);
  strcpy(mine, "abc");
  strcpy(orig, "abc");
  s21_strncat(mine, "", 5);
  strncat(orig, "", 5);
  ck_assert_mem_eq(mine, orig, BUF);
}
END_TEST

START_TEST(test_strncat_repeat) {
  char mine[BUF], orig[BUF];
  memset(mine, '-', BUF);
  memset(orig, '-', BUF);
  strcpy(mine, "a");
  strcpy(orig, "a");
  s21_strncat(mine, "bc", 5);
  s21_strncat(mine, "de", 5);
  strncat(orig, "bc", 5);
  strncat(orig, "de", 5);
  ck_assert_mem_eq(mine, orig, BUF);
}
END_TEST

START_TEST(test_strchr_basic) {
  const char* s = "hello world";
  ck_assert_ptr_eq(s21_strchr(s, 'h'), strchr(s, 'h'));
  ck_assert_ptr_eq(s21_strchr(s, 'l'), strchr(s, 'l'));
  ck_assert_ptr_eq(s21_strchr(s, 'd'), strchr(s, 'd'));
  ck_assert_ptr_eq(s21_strchr(s, ' '), strchr(s, ' '));
}
END_TEST

START_TEST(test_strchr_edge) {
  const char* s = "hello";
  ck_assert_ptr_eq(s21_strchr(s, 'z'), strchr(s, 'z'));
  ck_assert_ptr_eq(s21_strchr(s, '\0'), strchr(s, '\0'));
  ck_assert_ptr_eq(s21_strchr("", 'a'), strchr("", 'a'));
  ck_assert_ptr_eq(s21_strchr("", '\0'), strchr("", '\0'));
  ck_assert_ptr_eq(s21_strchr("x", 'x'), strchr("x", 'x'));
  ck_assert_ptr_eq(s21_strchr("aaa", 'a'), strchr("aaa", 'a'));
}
END_TEST

START_TEST(test_strncmp_basic) {
  ck_assert_int_eq(s21_strncmp("abc", "abc", 3), strncmp("abc", "abc", 3));
  ck_assert_int_lt(s21_strncmp("abc", "abd", 3), 0);
  ck_assert_int_gt(s21_strncmp("abd", "abc", 3), 0);
  ck_assert_int_eq(s21_strncmp("abc", "abd", 2), strncmp("abc", "abd", 2));
}
END_TEST

START_TEST(test_strncmp_length) {
  ck_assert_int_lt(s21_strncmp("ab", "abc", 5), 0);
  ck_assert_int_gt(s21_strncmp("abc", "ab", 5), 0);
  ck_assert_int_eq(s21_strncmp("abc", "abc", 100), strncmp("abc", "abc", 100));
  ck_assert_int_eq(s21_strncmp("", "", 5), strncmp("", "", 5));
  ck_assert_int_lt(s21_strncmp("", "a", 5), 0);
  ck_assert_int_gt(s21_strncmp("a", "", 5), 0);
  ck_assert_int_eq(s21_strncmp("abc", "xyz", 0), strncmp("abc", "xyz", 0));
}
END_TEST

START_TEST(test_strncmp_after_nul) {
  char a[10] = "ab";
  char b[10] = "ab";
  a[3] = 'X';
  b[3] = 'Y';
  ck_assert_int_eq(s21_strncmp(a, b, 10), strncmp(a, b, 10));
}
END_TEST

START_TEST(test_strncpy_basic) {
  char mine[BUF], orig[BUF];
  memset(mine, '-', BUF);
  memset(orig, '-', BUF);
  ck_assert_ptr_eq(s21_strncpy(mine, "abc", 8), mine);
  strncpy(orig, "abc", 8);
  ck_assert_mem_eq(mine, orig, BUF);
}
END_TEST

START_TEST(test_strncpy_edge) {
  char mine[BUF], orig[BUF];

  memset(mine, '-', BUF);
  memset(orig, '-', BUF);
  s21_strncpy(mine, "abcdefgh", 3);
  strncpy(orig, "abcdefgh", 3);
  ck_assert_mem_eq(mine, orig, BUF);

  memset(mine, '-', BUF);
  memset(orig, '-', BUF);
  s21_strncpy(mine, "abc", 3);
  strncpy(orig, "abc", 3);
  ck_assert_mem_eq(mine, orig, BUF);

  memset(mine, '-', BUF);
  memset(orig, '-', BUF);
  s21_strncpy(mine, "xyz", 0);
  strncpy(orig, "xyz", 0);
  ck_assert_mem_eq(mine, orig, BUF);

  memset(mine, '-', BUF);
  memset(orig, '-', BUF);
  s21_strncpy(mine, "", 10);
  strncpy(orig, "", 10);
  ck_assert_mem_eq(mine, orig, BUF);

  memset(mine, '-', BUF);
  memset(orig, '-', BUF);
  s21_strncpy(mine + 5, "abc", 6);
  strncpy(orig + 5, "abc", 6);
  ck_assert_mem_eq(mine, orig, BUF);
}
END_TEST

START_TEST(test_strcspn_basic) {
  ck_assert_uint_eq(s21_strcspn("hello world", "ol"),
                    strcspn("hello world", "ol"));
  ck_assert_uint_eq(s21_strcspn("abcdef", "d"), strcspn("abcdef", "d"));
  ck_assert_uint_eq(s21_strcspn("abcdef", "f"), strcspn("abcdef", "f"));
}
END_TEST

START_TEST(test_strcspn_edge) {
  ck_assert_uint_eq(s21_strcspn("hello", "h"), strcspn("hello", "h"));
  ck_assert_uint_eq(s21_strcspn("hello", "xyz"), strcspn("hello", "xyz"));
  ck_assert_uint_eq(s21_strcspn("hello", ""), strcspn("hello", ""));
  ck_assert_uint_eq(s21_strcspn("", "abc"), strcspn("", "abc"));
  ck_assert_uint_eq(s21_strcspn("", ""), strcspn("", ""));
  ck_assert_uint_eq(s21_strcspn("abc", "cba"), strcspn("abc", "cba"));
  ck_assert_uint_eq(s21_strcspn("test123", "0123456789"),
                    strcspn("test123", "0123456789"));
  ck_assert_uint_eq(s21_strcspn("path/to/file", "/"),
                    strcspn("path/to/file", "/"));
}
END_TEST

START_TEST(test_strerror_known) {
  for (int i = 0; i < 20; i++) {
    ck_assert_str_eq(s21_strerror(i), strerror(i));
  }
}
END_TEST

START_TEST(test_strerror_range) {
  ck_assert_str_eq(s21_strerror(0), strerror(0));
  ck_assert_str_eq(s21_strerror(33), strerror(33));
  ck_assert_str_eq(s21_strerror(100), strerror(100));
}
END_TEST

START_TEST(test_strerror_unknown) {
  ck_assert_str_eq(s21_strerror(-1), strerror(-1));
  ck_assert_str_eq(s21_strerror(-100), strerror(-100));
  ck_assert_str_eq(s21_strerror(500), strerror(500));
  ck_assert_str_eq(s21_strerror(9999), strerror(9999));
}
END_TEST

START_TEST(test_strlen_basic) {
  ck_assert_uint_eq(s21_strlen("hello"), strlen("hello"));
  ck_assert_uint_eq(s21_strlen(""), strlen(""));
  ck_assert_uint_eq(s21_strlen("a"), strlen("a"));
  ck_assert_uint_eq(s21_strlen("hello world 12345"),
                    strlen("hello world 12345"));
  ck_assert_uint_eq(s21_strlen(" \t\n"), strlen(" \t\n"));
}
END_TEST

START_TEST(test_strlen_long) {
  char big[1000];
  memset(big, 'x', 999);
  big[999] = '\0';
  ck_assert_uint_eq(s21_strlen(big), strlen(big));
}
END_TEST

START_TEST(test_strpbrk_basic) {
  const char* s = "hello world";
  ck_assert_ptr_eq(s21_strpbrk(s, "ol"), strpbrk(s, "ol"));
  ck_assert_ptr_eq(s21_strpbrk(s, "lo"), strpbrk(s, "lo"));
  ck_assert_ptr_eq(s21_strpbrk(s, "h"), strpbrk(s, "h"));
  ck_assert_ptr_eq(s21_strpbrk(s, "d"), strpbrk(s, "d"));
}
END_TEST

START_TEST(test_strpbrk_edge) {
  ck_assert_ptr_eq(s21_strpbrk("hello", "xyz"), strpbrk("hello", "xyz"));
  ck_assert_ptr_eq(s21_strpbrk("hello", ""), strpbrk("hello", ""));
  ck_assert_ptr_eq(s21_strpbrk("", "abc"), strpbrk("", "abc"));
  ck_assert_ptr_eq(s21_strpbrk("", ""), strpbrk("", ""));
  ck_assert_ptr_eq(s21_strpbrk("aaa", "a"), strpbrk("aaa", "a"));
  ck_assert_ptr_eq(s21_strpbrk("test123", "0123456789"),
                   strpbrk("test123", "0123456789"));
  ck_assert_ptr_eq(s21_strpbrk("no digits", "0123456789"),
                   strpbrk("no digits", "0123456789"));
}
END_TEST

START_TEST(test_strrchr_basic) {
  const char* s = "hello world";
  ck_assert_ptr_eq(s21_strrchr(s, 'o'), strrchr(s, 'o'));
  ck_assert_ptr_eq(s21_strrchr(s, 'l'), strrchr(s, 'l'));
  ck_assert_ptr_eq(s21_strrchr(s, 'h'), strrchr(s, 'h'));
  ck_assert_ptr_eq(s21_strrchr(s, 'd'), strrchr(s, 'd'));
}
END_TEST

START_TEST(test_strrchr_edge) {
  ck_assert_ptr_eq(s21_strrchr("hello", 'z'), strrchr("hello", 'z'));
  ck_assert_ptr_eq(s21_strrchr("hello", '\0'), strrchr("hello", '\0'));
  ck_assert_ptr_eq(s21_strrchr("", 'a'), strrchr("", 'a'));
  ck_assert_ptr_eq(s21_strrchr("", '\0'), strrchr("", '\0'));
  ck_assert_ptr_eq(s21_strrchr("aaaa", 'a'), strrchr("aaaa", 'a'));
  const char* path = "/usr/local/bin/file.txt";
  ck_assert_ptr_eq(s21_strrchr(path, '/'), strrchr(path, '/'));
  ck_assert_ptr_eq(s21_strrchr(path, '.'), strrchr(path, '.'));
}
END_TEST

START_TEST(test_strstr_basic) {
  const char* s = "hello world";
  ck_assert_ptr_eq(s21_strstr(s, "wor"), strstr(s, "wor"));
  ck_assert_ptr_eq(s21_strstr(s, "hello"), strstr(s, "hello"));
  ck_assert_ptr_eq(s21_strstr(s, "world"), strstr(s, "world"));
  ck_assert_ptr_eq(s21_strstr(s, "o w"), strstr(s, "o w"));
}
END_TEST

START_TEST(test_strstr_edge) {
  ck_assert_ptr_eq(s21_strstr("hello", "xyz"), strstr("hello", "xyz"));
  ck_assert_ptr_eq(s21_strstr("hello", ""), strstr("hello", ""));
  ck_assert_ptr_eq(s21_strstr("", "abc"), strstr("", "abc"));
  ck_assert_ptr_eq(s21_strstr("", ""), strstr("", ""));
  ck_assert_ptr_eq(s21_strstr("ab", "abcdef"), strstr("ab", "abcdef"));
  ck_assert_ptr_eq(s21_strstr("hello", "llox"), strstr("hello", "llox"));
  ck_assert_ptr_eq(s21_strstr("abcabc", "abc"), strstr("abcabc", "abc"));
  ck_assert_ptr_eq(s21_strstr("abc", "abc"), strstr("abc", "abc"));
  ck_assert_ptr_eq(s21_strstr("aaaa", "aa"), strstr("aaaa", "aa"));
  ck_assert_ptr_eq(s21_strstr("mississippi", "issi"),
                   strstr("mississippi", "issi"));
}
END_TEST

// Сравнивает всю последовательность токенов с эталонной реализацией.
static void compare_tokens(const char* source, const char* delim) {
  char mine[BUF], orig[BUF];
  strcpy(mine, source);
  strcpy(orig, source);
  char* tok_mine = s21_strtok(mine, delim);
  char* tok_orig = strtok(orig, delim);
  while (tok_mine != S21_NULL && tok_orig != NULL) {
    ck_assert_str_eq(tok_mine, tok_orig);
    tok_mine = s21_strtok(S21_NULL, delim);
    tok_orig = strtok(NULL, delim);
  }
  ck_assert_ptr_null(tok_mine);
  ck_assert_ptr_null(tok_orig);
}

START_TEST(test_strtok_basic) {
  compare_tokens("a,b,c", ",");
  compare_tokens("aa,bb,cc", ",");
  compare_tokens("abc", ",");
  compare_tokens("one", ",");
}
END_TEST

START_TEST(test_strtok_delimiters) {
  compare_tokens("a,,b", ",");
  compare_tokens(",,,a", ",");
  compare_tokens("a,,,", ",");
  compare_tokens(",a,", ",");
  compare_tokens("  hello   world  ", " ");
}
END_TEST

START_TEST(test_strtok_multiple_delims) {
  compare_tokens("a1b2c", "12");
  compare_tokens("a,b c;d", ", ;");
  compare_tokens("2024-01-15 10:30", "-: ");
  compare_tokens("mississippi", "is");
}
END_TEST

START_TEST(test_strtok_empty) {
  compare_tokens(",,,", ",");
  compare_tokens("", ",");
  compare_tokens("x", "x");
  compare_tokens("aaa", "a");
}
END_TEST

START_TEST(test_strtok_null_first) {
  char buf[BUF] = "";
  ck_assert_ptr_null(s21_strtok(buf, ","));
  ck_assert_ptr_null(s21_strtok(S21_NULL, ","));
}
END_TEST

Suite* string_suite(void) {
  Suite* suite = suite_create("s21_string");

  TCase* tc_mem = tcase_create("memory");
  tcase_add_test(tc_mem, test_memchr_basic);
  tcase_add_test(tc_mem, test_memchr_not_found);
  tcase_add_test(tc_mem, test_memchr_limit);
  tcase_add_test(tc_mem, test_memchr_binary);
  tcase_add_test(tc_mem, test_memcmp_equal);
  tcase_add_test(tc_mem, test_memcmp_different);
  tcase_add_test(tc_mem, test_memcmp_unsigned);
  tcase_add_test(tc_mem, test_memcmp_zeros);
  tcase_add_test(tc_mem, test_memcpy_basic);
  tcase_add_test(tc_mem, test_memcpy_edge);
  tcase_add_test(tc_mem, test_memcpy_types);
  tcase_add_test(tc_mem, test_memset_basic);
  tcase_add_test(tc_mem, test_memset_edge);
  suite_add_tcase(suite, tc_mem);

  TCase* tc_copy = tcase_create("copy");
  tcase_add_test(tc_copy, test_strncat_basic);
  tcase_add_test(tc_copy, test_strncat_edge);
  tcase_add_test(tc_copy, test_strncat_repeat);
  tcase_add_test(tc_copy, test_strncpy_basic);
  tcase_add_test(tc_copy, test_strncpy_edge);
  suite_add_tcase(suite, tc_copy);

  TCase* tc_search = tcase_create("search");
  tcase_add_test(tc_search, test_strchr_basic);
  tcase_add_test(tc_search, test_strchr_edge);
  tcase_add_test(tc_search, test_strrchr_basic);
  tcase_add_test(tc_search, test_strrchr_edge);
  tcase_add_test(tc_search, test_strpbrk_basic);
  tcase_add_test(tc_search, test_strpbrk_edge);
  tcase_add_test(tc_search, test_strstr_basic);
  tcase_add_test(tc_search, test_strstr_edge);
  tcase_add_test(tc_search, test_strcspn_basic);
  tcase_add_test(tc_search, test_strcspn_edge);
  suite_add_tcase(suite, tc_search);

  TCase* tc_compare = tcase_create("compare");
  tcase_add_test(tc_compare, test_strncmp_basic);
  tcase_add_test(tc_compare, test_strncmp_length);
  tcase_add_test(tc_compare, test_strncmp_after_nul);
  suite_add_tcase(suite, tc_compare);

  TCase* tc_misc = tcase_create("misc");
  tcase_add_test(tc_misc, test_strlen_basic);
  tcase_add_test(tc_misc, test_strlen_long);
  tcase_add_test(tc_misc, test_strerror_known);
  tcase_add_test(tc_misc, test_strerror_range);
  tcase_add_test(tc_misc, test_strerror_unknown);
  suite_add_tcase(suite, tc_misc);

  TCase* tc_tok = tcase_create("strtok");
  tcase_add_test(tc_tok, test_strtok_basic);
  tcase_add_test(tc_tok, test_strtok_delimiters);
  tcase_add_test(tc_tok, test_strtok_multiple_delims);
  tcase_add_test(tc_tok, test_strtok_empty);
  tcase_add_test(tc_tok, test_strtok_null_first);
  suite_add_tcase(suite, tc_tok);

  return suite;
}
