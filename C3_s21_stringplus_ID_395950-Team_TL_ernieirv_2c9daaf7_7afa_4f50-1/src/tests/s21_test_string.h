#ifndef S21_TEST_STRING_H
#define S21_TEST_STRING_H

#include <check.h>

#include "../s21_string.h"

Suite* string_suite(void);
Suite* special_suite(void);
Suite* sprintf_suite(void);
Suite* strerror_suite(void);
Suite* strlen_suite(void);

#endif
