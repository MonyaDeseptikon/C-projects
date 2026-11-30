#include <stdio.h>

#include "../common/flags_init.h"
#include "../common/main_arg.h"

int print_files(flag_condition, char**, int);
int number_print(int*);
int text_handler(FILE*, flag_condition, int*, int*, int*);

int main(int argc, char* argv[]) {
  int flag_count = 0;
  int file_count = 0;

  flag_condition f_c_cat;

  if (argc > 1) {
    flags_count(&flag_count, argc, (const char**)argv);
    files_count(&file_count, argc, (const char**)argv);
    if (file_count == 0) {
      printf("Вы не ввели файлов для обработки. Повторите попытку");
    } else {
      char* flags[flag_count];
      char* files[file_count];

      // fill_files_flags(flags, files, argc, argv);
      fill_flags(flags, argc, argv);
      fill_files(files, argc, argv);

      fill_flags_condition(&f_c_cat, flags, flag_count);

      print_files(f_c_cat, files, file_count);
    }
  } else {
    printf("Вы не ввели аргументы. Повторите попытку");
  }
  return 0;
}

int print_files(flag_condition f_c_cat_internal, char** files, int file_count) {
  int row_count_global = 1;
  int prev_char_global = -1;
  int char_count_global = 1;
  for (int i = 0; i < file_count; i++) {
    FILE* file = fopen(files[i], "r");
    if (file) {
      text_handler(file, f_c_cat_internal, &row_count_global, &prev_char_global,
                   &char_count_global);
      fclose(file);
    } else {
      printf("Не удалось открыть файл: %s", files[i]);
    }
  }
  return 0;
}

int text_handler(FILE* file, flag_condition f_c_cat_internal,
                 int* row_count_global, int* prev_char_global,
                 int* char_count_global) {
  int symbol;
  int row_count = *row_count_global;
  int char_count = *char_count_global;
  int prev_char = *prev_char_global;

  while ((symbol = fgetc(file)) != EOF) {
    int skip = 0;
    int next_char = fgetc(file);
    if (f_c_cat_internal.squeeze_blank) {
      if (symbol == '\n' && (prev_char == '\n' || prev_char == -1) &&
          (next_char == '\n')) {
        prev_char = symbol;
        ungetc(next_char, file);
        skip = 1;
      }
    }
    if (!skip) {
      if (f_c_cat_internal.number_nonblank) {
        if ((char_count == 1 && symbol != '\n') ||
            (prev_char == '\n' && symbol != '\n'))
          number_print(&row_count);
      }
      if (f_c_cat_internal.number_all && !f_c_cat_internal.number_nonblank) {
        if ((char_count == 1) || (prev_char == '\n')) number_print(&row_count);
      }
      if (f_c_cat_internal.print_tabs) {
        if (symbol == '\t') {
          putchar('^');
          symbol = 'I';
        }
      }
      if (f_c_cat_internal.end_line) {
        if (prev_char == '\r' && symbol == '\n') {
          putchar('^');
          putchar('M');
          putchar('$');
        } else if (symbol == '\n') {
          putchar('$');
        }
      }

      if (f_c_cat_internal.print_non_printing_posix) {
        if ((symbol >= 0 && symbol <= 8) || (symbol >= 12 && symbol <= 31)) {
          putchar('^');
          symbol = symbol + 64;
        } else if (symbol == 127) {
          putchar('^');
          symbol = '?';
        }
      }

      putchar(symbol);
      char_count++;
      prev_char = symbol;
      ungetc(next_char, file);
    }
  }
  *row_count_global = row_count;
  *prev_char_global = prev_char;
  *char_count_global = char_count;
  return 0;
}

int number_print(int* row_count) {
  printf("%6d\t", *row_count);
  (*row_count)++;
  return 0;
}
