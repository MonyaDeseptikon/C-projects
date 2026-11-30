#include "main_arg.h"

#include <stdio.h>
#include <string.h>

// CAT
int flags_count(int* flag_count, int argc, const char* argv[]) {
  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      (*flag_count)++;
    }
  }
  return 0;
}

int files_count(int* file_count, int argc, const char* argv[]) {
  for (int i = 1; i < argc; i++) {
    if (argv[i][0] != '-') {
      (*file_count)++;
    }
  }
  return 0;
}

int fill_flags(char* flags[], int argc, char* argv[]) {
  int flag_count = 0;

  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      flags[flag_count] = argv[i];
      flag_count++;
    }
  }
  return 0;
}

int fill_files(char* files[], int argc, char* argv[]) {
  int file_count = 0;

  for (int i = 1; i < argc; i++) {
    if (argv[i][0] != '-') {
      files[file_count] = argv[i];
      file_count++;
    }
  }
  return 0;
}

// GREP

int check_args_grep(int flags_count, int argc) {
  int check_result = 0;
  int arg_min = 3;  // Имя программы + шаблон + имя файла
  ((argc - flags_count) < arg_min) ? (check_result = 0) : (check_result = 1);
  return check_result;
}

int flag_count_grep(int* flag_count, int argc, const char* argv[]) {
  int start_without_prog_name = 1;
  for (int i = start_without_prog_name; i < argc; i++) {
    if (argv[i][0] == '-' && strcmp(argv[i], "-e") != 0) {
      (*flag_count)++;
    } else if (strcmp(argv[i], "-e") == 0) {
      (*flag_count)++;
      i++;
    }
  }
  return 0;
}

int patterns_count(int* pattern_count, int flag_count, int argc,
                   const char* argv[]) {
  int must_have_pattern_min = 1;
  if (flag_count == 0) {
    *pattern_count = must_have_pattern_min;
  } else {
    for (int i = 1; i < argc; i++) {
      if (strcmp(argv[i], "-e") == 0 && ((i + 1) < argc)) {
        (*pattern_count)++;
      }
    }
    if (*pattern_count == 0) {
      *pattern_count = must_have_pattern_min;
    }
  }
  return 0;
}

int files_count_grep(int* file_count, int flag_count, int argc,
                     const char* argv[]) {
  int start_without_prog_name = 1;
  int must_have_pattern_min = 1;

  if (flag_count == 0) {
    (*file_count) = argc - must_have_pattern_min - start_without_prog_name;
  } else {
    int e_is_exist = 0;
    int files_with_pattern = 0;
    for (int i = start_without_prog_name; i < argc; i++) {
      if (strcmp(argv[i], "-e") == 0) {
        e_is_exist = 1;
        i++;
      } else if (argv[i][0] == '-') {
        continue;
      } else {
        files_with_pattern++;
      }
    }
    if (e_is_exist) {
      (*file_count) = files_with_pattern;
    } else {
      (*file_count) = files_with_pattern - must_have_pattern_min;
    }
  }
  return 0;
}

int fill_flags_grep(char* flags[], int argc, char* argv[]) {
  int flag_count = 0;
  int start_without_prog_name = 1;

  for (int i = start_without_prog_name; i < argc; i++) {
    if (argv[i][0] == '-' && strcmp(argv[i], "-e") != 0) {
      flags[flag_count] = argv[i];
      flag_count++;
    } else if (strcmp(argv[i], "-e") == 0) {
      flags[flag_count] = argv[i];
      flag_count++;
      i++;
    }
  }
  return 0;
}

int fill_patterns_grep(char* pattern[], int flag_count, int argc, char* argv[],
                       int e_is_exist) {
  int start_without_prog_name = 1;
  int pattern_count_external = 0;

  if (flag_count == 0) {
    pattern[pattern_count_external] = argv[start_without_prog_name];
  } else {
    for (int i = start_without_prog_name; i < argc; i++) {
      if (argv[i][0] == '-') {
        if (strcmp(argv[i], "-e") == 0) {
          if ((i + 1) < argc) {
            pattern[pattern_count_external] = argv[i + 1];
            pattern_count_external++;
            i++;
          } else {
            printf("Вы не ввели шаблон после -е.");
          }
        } else {
          continue;
        }
      } else if (!e_is_exist) {
        pattern[pattern_count_external] = argv[i];
        e_is_exist = 1;
      }
    }
  }
  return 0;
}

int fill_files_grep(char* files[], int argc, char* argv[], int e_is_exist) {
  int start_without_prog_name = 1;
  int file_count_external = 0;

  for (int i = start_without_prog_name; i < argc; i++) {
    if (argv[i][0] == '-') {
      if (strcmp(argv[i], "-e") == 0) {
        i++;
      } else {
        continue;
      }
    } else if (e_is_exist) {
      files[file_count_external] = argv[i];
      file_count_external++;
    } else {
      e_is_exist = 1;
    }
  }
  return 0;
}
