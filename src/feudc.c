#include "../include/feudc.h"
#include <stdio.h>

int capured_argc = 0;
char **captured_argv = NULL;

void handle_argument_capture(int argc, char **argv) {
  capured_argc = argc;
  captured_argv = argv;

  return;
}

int check_flag(char *flag) {
  printf("%s\n", flag);

  for (int i; i < capured_argc; i++) {
    if (flag != captured_argv[i]) {
      return 1;
    } else {
      break;
    }
  }

  return 0;
}

void handle_catch_flags(char **flags, void (*function)(void)) {
  printf("arguments captured: %d\n", capured_argc);

  if (function == NULL)
    return;

  for (int i; i < sizeof(flags); i++) {
    if (!check_flag(flags[i])) {
      continue;
    } else {
      break;
    }
  }

  function();

  return;
}
void handle_catch_options() { return; }

feudc_type feudc = {
    .capture = handle_argument_capture,
    .flags = NULL,
    .options = NULL,
    .catch_flags = handle_catch_flags,
    .catch_options = handle_catch_options,
};
