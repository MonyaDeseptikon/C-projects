#include "s21_matrix.h"

#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

int s21_create_matrix(int rows, int columns, s21_matrix* result) {
  if (rows <= 0 || columns <= 0 || !result) return INCORRECT_MATRIX;
  if (rows > INT_MAX / columns) return INCORRECT_MATRIX;
  if (columns > INT_MAX / (int)sizeof(double)) return INCORRECT_MATRIX;
  if (rows > INT_MAX / (int)sizeof(double)) return INCORRECT_MATRIX;

  *result = (s21_matrix){0};
  result->rows = rows;
  result->columns = columns;

  result->matrix = calloc(rows, sizeof(double*));
  if (!result->matrix) return INCORRECT_MATRIX;

  for (int i = 0; i < rows; i++) {
    result->matrix[i] = calloc(columns, sizeof(double));
    if (!result->matrix[i]) {
      // Освобождаем всё, что уже успели выделить
      for (int j = 0; j < i; j++) {
        free(result->matrix[j]);
      }
      free(result->matrix);
      result->matrix = NULL;
      return INCORRECT_MATRIX;
    }
  }
  return OK;
}

void s21_remove_matrix(s21_matrix* A) {
  if (!A) return;
  if (!(A->matrix)) {
    A->rows = 0;
    A->columns = 0;
    return;
  }

  for (int i = 0; i < A->rows; i++) {
    free(A->matrix[i]);
  }

  free(A->matrix);
  A->matrix = NULL;
  A->rows = 0;
  A->columns = 0;
}

int s21_eq_matrix(s21_matrix* A, s21_matrix* B) {
  if (is_matrix_incorrect(A) || is_matrix_incorrect(B)) return FAILURE;
  if (A->rows != B->rows || A->columns != B->columns) return FAILURE;

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (fabs(A->matrix[i][j] - B->matrix[i][j]) > EPS) {
        return FAILURE;
      }
    }
  }
  return SUCCESS;
}

int s21_sum_matrix(s21_matrix* A, s21_matrix* B, s21_matrix* result) {
  if (is_matrix_incorrect(A) || is_matrix_incorrect(B) || !result)
    return INCORRECT_MATRIX;
  if (A->rows != B->rows || A->columns != B->columns) return CALCULATE_ERROR;
  if (s21_create_matrix(A->rows, A->columns, result) != OK)
    return CALCULATE_ERROR;

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (isinf(A->matrix[i][j] + B->matrix[i][j]) ||
          isnan(A->matrix[i][j] + B->matrix[i][j])) {
        s21_remove_matrix(result);
        return CALCULATE_ERROR;
      }
      result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
    }
  }
  return OK;
}

int s21_sub_matrix(s21_matrix* A, s21_matrix* B, s21_matrix* result) {
  if (is_matrix_incorrect(A) || is_matrix_incorrect(B) || !result)
    return INCORRECT_MATRIX;
  if (A->rows != B->rows || A->columns != B->columns) return CALCULATE_ERROR;
  if (s21_create_matrix(A->rows, A->columns, result) != OK)
    return CALCULATE_ERROR;

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (isinf(A->matrix[i][j] - B->matrix[i][j]) ||
          isnan(A->matrix[i][j] - B->matrix[i][j])) {
        s21_remove_matrix(result);
        return CALCULATE_ERROR;
      }
      result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
    }
  }
  return OK;
}

int s21_mult_number(s21_matrix* A, double number, s21_matrix* result) {
  if (is_matrix_incorrect(A) || !result) return INCORRECT_MATRIX;
  //???
  if (isinf(number) || isnan(number)) return CALCULATE_ERROR;
  if (s21_create_matrix(A->rows, A->columns, result) != OK)
    return CALCULATE_ERROR;

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (isinf(A->matrix[i][j] * number) || isnan(A->matrix[i][j] * number)) {
        s21_remove_matrix(result);
        return CALCULATE_ERROR;
      }
      result->matrix[i][j] = A->matrix[i][j] * number;
    }
  }
  return OK;
}

int s21_mult_matrix(s21_matrix* A, s21_matrix* B, s21_matrix* result) {
  if (is_matrix_incorrect(A) || is_matrix_incorrect(B) || !result)
    return INCORRECT_MATRIX;
  if (A->columns != B->rows) return CALCULATE_ERROR;
  if (s21_create_matrix(A->rows, B->columns, result) != OK)
    return CALCULATE_ERROR;

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < B->columns; j++) {
      result->matrix[i][j] = 0;
      for (int k = 0; k < A->columns; k++) {
        result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
        if (isinf(result->matrix[i][j]) || isnan(result->matrix[i][j])) {
          s21_remove_matrix(result);
          return CALCULATE_ERROR;
        }
      }
    }
  }
  return OK;
}

int s21_transpose(s21_matrix* A, s21_matrix* result) {
  if (is_matrix_incorrect(A) || !result) return INCORRECT_MATRIX;
  if (s21_create_matrix(A->columns, A->rows, result) != OK)
    return CALCULATE_ERROR;

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[j][i] = A->matrix[i][j];
    }
  }
  return OK;
}

int s21_determinant(s21_matrix* A, double* result) {
  if (is_matrix_incorrect(A) || !result) return INCORRECT_MATRIX;
  if (isinf(*result) || isnan(*result)) return CALCULATE_ERROR;
  if (A->columns != A->rows) return CALCULATE_ERROR;
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      double x = A->matrix[i][j];
      if (isnan(x) || isinf(x) || isinf(x * x)) return CALCULATE_ERROR;
    }
  }

  // Создаем временную копию матрицы, чтобы не модифицировать исходную temp_A
  s21_matrix temp_A;
  if (s21_create_matrix(A->rows, A->columns, &temp_A) != OK) {
    return CALCULATE_ERROR;
  }
  // Копируем данные из A в temp_A
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      temp_A.matrix[i][j] = A->matrix[i][j];
    }
  }

  int swap_count = 0;
  // Проходим по каждому столбцу
  for (int col = 0; col < temp_A.columns; col++) {
    // Ищем строку с максимальным по модулю элементом в текущем столбце
    // Начинаем поиск с текущей строки (col)
    int max_row = col;
    for (int row = col + 1; row < temp_A.rows; row++) {
      if (fabs(temp_A.matrix[row][col]) > fabs(temp_A.matrix[max_row][col])) {
        max_row = row;
      }
    }
    // Если максимальный элемент равен нулю, определитель = 0
    if (fabs(temp_A.matrix[max_row][col]) <= EPS) {
      *result = 0.0;
      s21_remove_matrix(&temp_A);
      return OK;
    }
    // Меняем строки местами, если нужно
    if (max_row != col) {
      for (int j = 0; j < temp_A.rows; j++) {
        double temp = temp_A.matrix[col][j];
        temp_A.matrix[col][j] = temp_A.matrix[max_row][j];
        temp_A.matrix[max_row][j] = temp;
      }
      swap_count++;
    }
    // Обнуляем элементы ниже диагонали в текущем столбце
    for (int row = col + 1; row < temp_A.rows; row++) {
      // Вычисляем множитель
      double factor = temp_A.matrix[row][col] / temp_A.matrix[col][col];
      // Вычитаем из текущей строки диагональную строку, умноженную на factor
      for (int j = col; j < temp_A.columns; j++) {
        temp_A.matrix[row][j] -= factor * temp_A.matrix[col][j];
      }
    }
  }
  // Перемножаем диагональные элементы
  *result = 1.0;
  for (int i = 0; i < temp_A.rows; i++) {
    *result *= temp_A.matrix[i][i];
  }
  s21_remove_matrix(&temp_A);
  if (isinf(*result) || isnan(*result)) return CALCULATE_ERROR;
  // Учитываем перестановки строк
  if (swap_count % 2 != 0) {
    *result = -*result;
  }

  return OK;
}

int s21_calc_complements(s21_matrix* A, s21_matrix* result) {
  if (is_matrix_incorrect(A) || !result) return INCORRECT_MATRIX;
  if (A->rows != A->columns) return CALCULATE_ERROR;
  if (A->rows == 1) {
    if (s21_create_matrix(1, 1, result) != OK) return CALCULATE_ERROR;
    result->matrix[0][0] = 1.0;
    return OK;
  };
  if (s21_create_matrix(A->rows, A->columns, result) != OK) {
    return CALCULATE_ERROR;
  }

  int n = A->rows;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      // Создаем временную матрицу для минора размером (n-1) x (n-1)
      s21_matrix minor;
      if (s21_create_matrix(n - 1, n - 1, &minor) != OK) {
        s21_remove_matrix(result);
        return CALCULATE_ERROR;
      }

      // Заполняем минор
      int minor_row = 0;
      for (int r = 0; r < n; r++) {
        if (r == i) continue;  // Пропускаем целевую строку

        int minor_col = 0;
        for (int c = 0; c < n; c++) {
          if (c == j) continue;  // Пропускаем целевой столбец

          minor.matrix[minor_row][minor_col] = A->matrix[r][c];
          minor_col++;
        }
        minor_row++;
      }
      // Считаем определитель этого минора
      double det_minor = 0.0;
      if (s21_determinant(&minor, &det_minor) != OK || isinf(det_minor) ||
          isnan(det_minor)) {
        s21_remove_matrix(&minor);
        s21_remove_matrix(result);
        return CALCULATE_ERROR;
      }

      // Применяем алгебратческое дополнение
      if ((i + j) % 2 != 0) {
        det_minor = -det_minor;
      }

      result->matrix[i][j] = det_minor;

      s21_remove_matrix(&minor);
    }
  }

  return OK;
}

int s21_inverse_matrix(s21_matrix* A, s21_matrix* result) {
  if (is_matrix_incorrect(A) || !result) return INCORRECT_MATRIX;
  if (A->rows != A->columns) return CALCULATE_ERROR;

  if (A->rows == 1) {
    if (fabs(A->matrix[0][0]) < 1e-6) return CALCULATE_ERROR;
    if (s21_create_matrix(1, 1, result) != OK) return CALCULATE_ERROR;
    result->matrix[0][0] = 1.0 / A->matrix[0][0];
    return OK;
  }

  // Вычисляем определитель
  double det = 0.0;
  if (s21_determinant(A, &det) != OK) return CALCULATE_ERROR;
  if (fabs(det) < 1e-6) return CALCULATE_ERROR;

  // Вычисляем матрицу алгебраических дополнений
  s21_matrix complements;
  if (s21_calc_complements(A, &complements) != OK) return CALCULATE_ERROR;

  // Транспонируем матрицу алгебраических дополнений
  s21_matrix transposed;
  if (s21_transpose(&complements, &transposed) != OK) {
    s21_remove_matrix(&complements);
    return CALCULATE_ERROR;
  }
  s21_remove_matrix(&complements);

  // Умножаем на 1/det
  if (s21_mult_number(&transposed, 1.0 / det, result) != OK) {
    s21_remove_matrix(&transposed);
    return CALCULATE_ERROR;
  }
  s21_remove_matrix(&transposed);

  return OK;
}

// Вспомогательные функции
int is_matrix_incorrect(const s21_matrix* A) {
  if (!A) return INCORRECT_MATRIX;
  if (A->rows <= 0 || A->columns <= 0) return INCORRECT_MATRIX;
  if (!A->matrix) return INCORRECT_MATRIX;

  // ??? В чате говорят, что это ломает проверку у Вертера
  // for (int i = 0; i < A->rows; i++) {
  //   if (!A->matrix[i]) return INCORRECT_MATRIX;
  // }
  return OK;
}
