#include "../include/feudc.h"
#include <string.h>

int captured_argc = 0;
char **captured_argv = NULL;

void handle_argument_capture(int argc, char **argv) {
  captured_argc = argc;
  captured_argv = argv;

  return;
}

int compare(char *origin, char *checking_against, int count) {
  if (origin == NULL)
    return 1;

  if (strcmp(origin, checking_against) == 0) {
    return 0;
  }

  return 1;
}

void handle_catch_flags(char **flags, void (*function)(void)) {
  if (function == NULL || flags == NULL || captured_argc < 2) {
    return;
  }

  for (int i = 1; i < captured_argc; i++) {  // Go through argv
    for (int x = 0; flags[x] != NULL; x++) { // Stop at NULL terminator
      if (compare(flags[x], captured_argv[i], x) == 0) {
        function();
        return;
      }
    }
  }
}

void handle_catch_options(char **options, void (*function)(void)) {
  if (function == NULL || options == NULL || captured_argc < 2) {
    return;
  }

  for (int i = 1; i < captured_argc; i++) {    // Go through argv
    for (int x = 0; options[x] != NULL; x++) { // Stop at NULL terminator
      if (compare(options[x], captured_argv[i], x) == 0) {
        function();
        return;
      }
    }
  }
}

feudc_type feudc = {
    .capture = handle_argument_capture,
    .flags = NULL,
    .options = NULL,
    .catch_flags = handle_catch_flags,
    .catch_options = handle_catch_options,
};
