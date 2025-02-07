#include "modules.h"
#include "string_vec.h"
#include "unicode.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void do_math(const char *restrict query, struct string_ref_vec *filt) {
  char result[128] = "qalc -t -m 1000  \"";
  result[sizeof(result) - 1] = '\0'; // Ensure null termination
  strncat(result, query, sizeof(result) - 1);
  strncat(result, "\"", sizeof(result) - 1);
  // execute command
  FILE *fp = popen(result, "r");
  // extract String from FILE
  fgets(result, 50, fp);
  pclose(fp);
  // print result
  if (result != NULL) {
    // printf(result);
    char math_result[128] = "=";
    strncat(math_result, result, sizeof(math_result) - 1);
    math_result[strlen(math_result) - 1] = '\0';
    string_ref_vec_add(filt, utf8_normalize(math_result));
  }
}
bool math_result(char *suggestion, char *query) {
  // notification

  char notfy[128] = "notify-send \"";
  strncat(notfy, query, sizeof(notfy) - 1);
  strncat(notfy, "\" ", sizeof(notfy) - 1);
  strncat(notfy, suggestion, sizeof(notfy) - 1);
  strncat(notfy, "\"", sizeof(notfy) - 1);
  system(notfy);
  // copy
  char copy[128] = "wl-copy \"";
  strncat(copy, suggestion, sizeof(suggestion) - 1);
  strncat(copy, "\"", sizeof(notfy) - 1);
  system(copy);

  return true;
}

void do_search(const char *restrict query, struct string_ref_vec *filt) {
  char search[128] = "? search";
  string_ref_vec_add(filt, utf8_normalize(search));
}

bool module_search_run(char *query) {
  char command[128] = "firefox --search \"";
  strncat(command, query, sizeof(command) - 1);
  strncat(command, "\"", sizeof(command) - 1);
  system(command);
  return true;
}

bool execute_module(char *suggestion, char *query) {
  char prefix = suggestion[0];
  memmove(suggestion, suggestion + 1, strlen(suggestion));
  switch (prefix) {
  case '=':
    return math_result(suggestion, query);
  case '?':
    return module_search_run(query);
  // add more modules
  default:
    return false;
  }
}

void add_module_suggestions(struct tofi *tofi, const char *restrict query,
                            struct string_ref_vec *filt) {
  if (tofi->module_math)
    do_math(query, filt);
  if (tofi->module_search)
    do_search(query, filt);
  // add more modules
}
