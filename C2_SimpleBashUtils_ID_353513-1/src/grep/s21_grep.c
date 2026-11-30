
#include <locale.h>
#include <regex.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

#include "../common/flags_init.h"
#include "../common/main_arg.h"
#include "auxiliary.h"

int files_handler(flag_condition*, char*[], int, char*[], int);
int text_handler(FILE*, flag_condition*, regex_t, const char*);

int main(int argc, char* argv[]) {
  int flag_count = 0;
  int pattern_count = 0;
  int file_count = 0;

  flag_condition f_c_grep;

  setlocale(LC_ALL, "");

  flag_count_grep(&flag_count, argc, (const char**)argv);

  if (check_args_grep(flag_count, argc)) {
    patterns_count(&pattern_count, flag_count, argc, (const char**)argv);

    files_count_grep(&file_count, flag_count, argc, (const char**)argv);

    char* flags[flag_count];
    char* pattern[pattern_count];
    char* files[file_count];

    fill_flags_grep(flags, argc, argv);

    fill_flags_condition_grep(&f_c_grep, flags, flag_count);

    fill_patterns_grep(pattern, flag_count, argc, argv, f_c_grep.pattern);

    fill_files_grep(files, argc, argv, f_c_grep.pattern);

    files_handler(&f_c_grep, pattern, pattern_count, files, file_count);

  } else {
    printf("Вы не ввели достаточное количество аргументов");
  }
  return 0;
}

int files_handler(flag_condition* f_c_grep_internal, char** pattern,
                  int pattern_count, char** files, int file_count) {
  regex_t regex_comp;

  char* regex_common = make_regex(pattern, pattern_count);
  if (!regex_common) {
    fprintf(stderr, "Не удалось создать шаблон. Попробуйте еще раз\n");
    exit(1);
  }

  int status_reg_comp =
      f_c_grep_internal->ignore_case
          ? regcomp(&regex_comp, regex_common, REG_EXTENDED | REG_ICASE)
          : regcomp(&regex_comp, regex_common, REG_EXTENDED);
  free(regex_common);
  if (status_reg_comp) {
    printf("Шаблон не скомпилировался. Попробуйте еще раз");
    exit(1);
  }

  for (int i = 0; i < file_count; i++) {
    FILE* file = fopen(files[i], "rb");
    if (file) {
      const char* file_name_send = (file_count > 1) ? files[i] : NULL;
      text_handler(file, f_c_grep_internal, regex_comp, file_name_send);
      fclose(file);
    } else {
      printf("Не удалось открыть файл: %s\n", files[i]);
    }
  }

  regfree(&regex_comp);
  return 0;
}

int text_handler(FILE* file, flag_condition* f_c_grep_internal,
                 regex_t regex_comp, const char* file_i) {
  size_t lenth_line = 0;
  char* read_line = NULL;
  int match;
  int row_count_print = 1;
  int row_count_match = 0;
  ssize_t char_count;

  match = f_c_grep_internal->invert_match ? REG_NOMATCH : 0;

  while ((char_count = getline(&read_line, &lenth_line, file)) != -1) {
    if (match == regexec(&regex_comp, read_line, 0, NULL, 0)) {
      row_count_match++;
      if (!f_c_grep_internal->count && !f_c_grep_internal->files_with_matches) {
        if (f_c_grep_internal->line_number) {
          file_i != NULL
              ? printf("%s:%d:%s", file_i, row_count_print, read_line)
              : printf("%d:%s", row_count_print, read_line);

        } else {
          file_i != NULL ? printf("%s:%s", file_i, read_line)
                         : printf("%s", read_line);
        }
        if (read_line[char_count - 1] != '\n') {
          printf("%c", '\n');
        }
      }
    }
    row_count_print++;
    if (read_line) {
      free(read_line);
      read_line = NULL;
      lenth_line = 0;
    }
  }
  if (f_c_grep_internal->files_with_matches) {
    printf("%s\n", file_i);
  } else if (f_c_grep_internal->count) {
    printf("%s:%d\n", file_i, row_count_match);
  }
  if (read_line) {
    free(read_line);
    read_line = NULL;
    lenth_line = 0;
  }
  return 0;
}