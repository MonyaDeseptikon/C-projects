#ifndef MAIN_ARG_H
#define MAIN_ARG_H

// CAT
int files_count(int*, int, const char*[]);
int flags_count(int*, int, const char*[]);
int fill_flags(char*[], int, char*[]);
int fill_files(char*[], int, char*[]);

// GREP
int check_args_grep(int, int);
int flag_count_grep(int*, int, const char*[]);
int patterns_count(int*, int, int, const char*[]);
int files_count_grep(int*, int, int, const char*[]);
int fill_flags_grep(char*[], int, char*[]);
int fill_patterns_grep(char*[], int, int, char*[], int);
int fill_files_grep(char*[], int, char*[], int);

#endif
