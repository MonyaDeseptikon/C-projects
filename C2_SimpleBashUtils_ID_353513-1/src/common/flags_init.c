#include "flags_init.h"

#include <string.h>

int fill_flags_condition(flag_condition* f_c_for_fill, char** flags,
                         int flag_count) {
  // CAT FLAGS
  //     0 number_nonblank;
  //     1 number_all;
  //     2 end_line;
  //     3 squeeze_blank;
  //     4 print_tabs;
  //     -v print_non_printing_posix;
  f_c_for_fill->number_nonblank = 0;
  f_c_for_fill->number_all = 0;
  f_c_for_fill->end_line = 0;
  f_c_for_fill->squeeze_blank = 0;
  f_c_for_fill->print_tabs = 0;
  f_c_for_fill->print_non_printing_posix = 0;

  for (int i = 0; i < flag_count; i++) {
    if (strcmp(flags[i], "-b") == 0 ||
        strcmp(flags[i], "--number-nonblank") == 0) {
      f_c_for_fill->number_nonblank = 1;
    } else if (strcmp(flags[i], "-e") == 0) {
      f_c_for_fill->end_line = 1;
      f_c_for_fill->print_non_printing_posix = 1;
    } else if (strcmp(flags[i], "-E") == 0) {
      f_c_for_fill->end_line = 1;
    } else if (strcmp(flags[i], "-n") == 0 ||
               strcmp(flags[i], "--number") == 0) {
      f_c_for_fill->number_all = 1;
    } else if (strcmp(flags[i], "--squeeze-blank") == 0 ||
               strcmp(flags[i], "-s") == 0) {
      f_c_for_fill->squeeze_blank = 1;
    } else if (strcmp(flags[i], "-t") == 0) {
      f_c_for_fill->print_tabs = 1;
      f_c_for_fill->print_non_printing_posix = 1;
    } else if (strcmp(flags[i], "-T") == 0) {
      f_c_for_fill->print_tabs = 1;
    } else if (strcmp(flags[i], "-v") == 0) {
      f_c_for_fill->print_non_printing_posix = 1;
    }
  }
  return 0;
}

int fill_flags_condition_grep(flag_condition* f_c_for_fill, char** flags,
                              int flag_count) {
  // GREP FLAGS
  //     -e pattern;
  //     -i ignore_case;
  //     -v invert_match;
  //     -c count;
  //     -l files_with_matches;
  //     -n line_number;
  f_c_for_fill->pattern = 0;
  f_c_for_fill->ignore_case = 0;
  f_c_for_fill->invert_match = 0;
  f_c_for_fill->count = 0;
  f_c_for_fill->files_with_matches = 0;
  f_c_for_fill->line_number = 0;

  for (int i = 0; i < flag_count; i++) {
    if (strcmp(flags[i], "-e") == 0) {
      f_c_for_fill->pattern = 1;
    } else if (strcmp(flags[i], "-i") == 0) {
      f_c_for_fill->ignore_case = 1;
    } else if (strcmp(flags[i], "-v") == 0) {
      f_c_for_fill->invert_match = 1;
    } else if (strcmp(flags[i], "-c") == 0) {
      f_c_for_fill->count = 1;
    } else if (strcmp(flags[i], "-l") == 0) {
      f_c_for_fill->files_with_matches = 1;
    } else if (strcmp(flags[i], "-n") == 0) {
      f_c_for_fill->line_number = 1;
    }
  }

  return 0;
}