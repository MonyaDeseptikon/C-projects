#ifndef FLAGS_INIT_H
#define FLAGS_INIT_H

typedef struct {
  // CAT FLAGS
  int number_nonblank;
  int number_all;
  int end_line;
  int squeeze_blank;
  int print_tabs;
  int print_non_printing_posix;

  // GREP FLAGS
  int pattern;
  int ignore_case;
  int invert_match;
  int count;
  int files_with_matches;
  int line_number;
} flag_condition;

int fill_flags_condition(flag_condition*, char**, int);
int fill_flags_condition_grep(flag_condition*, char**, int);

#endif