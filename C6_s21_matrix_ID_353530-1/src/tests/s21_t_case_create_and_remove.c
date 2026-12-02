#include "s21_tests.h"

// проверяет выделение памяти
static int s21_check_alloc(const s21_matrix* test_matrix);

// создание квадратных матриц и их очистка
START_TEST(create_and_remove_square) {
  s21_matrix test_matrix = {0};
  int create_res = 0;
  int alloc_success = 0;
  int remove_success = 0;

  create_res = s21_create_matrix(_i, _i, &test_matrix);
  if (create_res == 0) alloc_success = s21_check_alloc(&test_matrix);

  s21_remove_matrix(&test_matrix);
  if (test_matrix.matrix == NULL && test_matrix.rows == 0 &&
      test_matrix.columns == 0)
    remove_success = 1;

  ck_assert_msg(create_res == OK && alloc_success == 1 && remove_success == 1,
                "\n\"TEST create_and_remove_square\" \
" RED "FAILED\n" RESET
                "_i = %d\n"
                "create_res = %d\n"
                "alloc_success = %d\n"
                "remove_success = %d\n",
                _i, create_res, alloc_success, remove_success);
}
END_TEST

// создание некорректных квадратных матриц и их очистка
START_TEST(create_and_remove_square_i) {
  s21_matrix test_matrix = {0};
  int create_res = 0;
  int alloc_success = 0;
  int remove_success = 0;

  create_res = s21_create_matrix(_i, _i, &test_matrix);
  if (create_res == 0) alloc_success = s21_check_alloc(&test_matrix);

  s21_remove_matrix(&test_matrix);
  if (test_matrix.matrix == NULL && test_matrix.rows == 0 &&
      test_matrix.columns == 0)
    remove_success = 1;

  ck_assert_msg(create_res == INCORRECT_MATRIX && alloc_success == 0 &&
                    remove_success == 1,
                "\n\"TEST create_and_remove_square_i\" \
" RED "FAILED\n" RESET
                "_i = %d\n"
                "create_res = %d\n"
                "alloc_success = %d\n"
                "remove_success = %d\n",
                _i, create_res, alloc_success, remove_success);
}
END_TEST

// создание прямоугольных матриц и их очистка
START_TEST(create_and_remove_rectangle) {
  s21_matrix test_matrix = {0};
  int create_res = 0;
  int alloc_success = 0;
  int remove_success = 0;
  int rows = s21_m_sizes[_i].rows;
  int cols = s21_m_sizes[_i].cols;

  create_res = s21_create_matrix(rows, cols, &test_matrix);
  if (create_res == 0) alloc_success = s21_check_alloc(&test_matrix);

  s21_remove_matrix(&test_matrix);
  if (test_matrix.matrix == NULL && test_matrix.rows == 0 &&
      test_matrix.columns == 0)
    remove_success = 1;

  ck_assert_msg(create_res == OK && alloc_success == 1 && remove_success == 1,
                "\n\"TEST create_and_remove_rectangle\" \
" RED "FAILED\n" RESET
                "rows = %d\n"
                "cols = %d\n"
                "create_res = %d\n"
                "alloc_success = %d\n"
                "remove_success = %d\n",
                rows, cols, create_res, alloc_success, remove_success);
}
END_TEST

// создание некорректных матриц и их очистка
START_TEST(create_and_remove_rectangle_i) {
  s21_matrix test_matrix = {0};
  int create_res = 0;
  int rows = s21_i_m_sizes[_i].rows;
  int cols = s21_i_m_sizes[_i].cols;

  create_res = s21_create_matrix(rows, cols, &test_matrix);

  s21_remove_matrix(&test_matrix);
  if (test_matrix.matrix == NULL && test_matrix.rows == 0 &&
      test_matrix.columns == 0) {
  }

  ck_assert_msg(create_res == INCORRECT_MATRIX,
                "\n\"TEST create_and_remove_rectangle_i\" \
" RED "FAILED\n" RESET
                "rows = %d\n"
                "cols = %d\n"
                "create_res = %d\n",
                rows, cols, create_res);
}
END_TEST

// создание матриц и их очистка по указателю NULL
START_TEST(create_and_remove_null_matrix) {
  int create_res = 0;

  create_res = s21_create_matrix(1, 1, NULL);
  s21_remove_matrix(NULL);

  ck_assert_msg(create_res == INCORRECT_MATRIX,
                "\n\"TEST create_and_remove_null_matrix\" " RED "FAILED\n" RESET
                "create_res = %d\n",
                create_res);
}
END_TEST

// создание матрицы и двойная очистка
START_TEST(create_and_double_remove) {
  s21_matrix test_matrix = {0};
  int create_res = 0;

  create_res = s21_create_matrix(1, 1, &test_matrix);
  s21_remove_matrix(&test_matrix);
  s21_remove_matrix(&test_matrix);

  ck_assert_msg(create_res == OK && test_matrix.matrix == NULL &&
                    test_matrix.rows == 0 && test_matrix.columns == 0,
                "\"TEST create_and_double_remove\" " RED "FAILED\n" RESET
                "create_res = %d\n"
                "test_matrix.matrix = %p\n"
                "test_matrix.rows = %d\n"
                "test_matrix.columns = %d\n",
                create_res, (void*)test_matrix.matrix, test_matrix.rows,
                test_matrix.columns);
}
END_TEST

static int s21_check_alloc(const s21_matrix* test_matrix) {
  int i = test_matrix->rows;
  int j = test_matrix->columns;
  int alloc_success = 1;
  for (int row = 0; row < i && alloc_success; row++) {
    for (int col = 0; col < j && alloc_success; col++) {
      if (test_matrix->matrix[row]) {
        alloc_success = test_matrix->matrix[row][col] == 0.0 ? 1 : 0;
      }
    }
  }
  return alloc_success;
}

TCase* s21_t_case_create_and_remove(void) {
  TCase* t_case = tcase_create("matrix_create_and_remove");
  tcase_add_loop_test(t_case, create_and_remove_square, 1, 11);
  tcase_add_loop_test(t_case, create_and_remove_square_i, -1, 1);
  tcase_add_loop_test(t_case, create_and_remove_rectangle, 0, SIZES_LEN);
  tcase_add_loop_test(t_case, create_and_remove_rectangle_i, 0, I_SIZES_LEN);
  tcase_add_test(t_case, create_and_remove_null_matrix);
  tcase_add_test(t_case, create_and_double_remove);

  return t_case;
}
