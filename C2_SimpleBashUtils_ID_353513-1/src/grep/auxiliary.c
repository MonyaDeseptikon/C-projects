#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* make_regex(const char* pattern[], int pattern_count) {
  char* result;
  const char* regex_any = ".*";
  const char* regex_or = "|";
  int regex_any_count = strlen(regex_any);
  int regex_or_count = strlen(regex_or);

  size_t len_regex = 0;
  for (int i = 0; i < pattern_count; i++) {
    if (i < (pattern_count - 1)) {
      len_regex += regex_any_count + strlen(pattern[i]) + regex_any_count +
                   regex_or_count;
    } else {
      len_regex += regex_any_count + strlen(pattern[i]) + regex_any_count;
    }
  }
  result = malloc((len_regex + 1) * sizeof(char));
  result[0] = '\0';

  for (int i = 0; i < pattern_count; i++) {
    if (i < (pattern_count - 1)) {
      strcat(result, regex_any);
      strcat(result, pattern[i]);
      strcat(result, regex_any);
      strcat(result, regex_or);
    } else {
      strcat(result, regex_any);
      strcat(result, pattern[i]);
      strcat(result, regex_any);
    }
  }

  return result;
}
