/*
 * feudc  :  a argument parser for C
 * Copyright (C) 2026 cpkg-team

 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.

 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.

 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "../include/feudc.h"
#include <stdio.h>
#include <string.h>

int captured_argc = 0;
char **captured_argv = NULL;

void handle_argument_capture(int argc, char **argv) {
  captured_argc = argc;
  captured_argv = argv;

  return;
}

static int argv_contains(const char *target) {
  if (target == NULL || captured_argv == NULL) {
    return 0;
  }

  for (int i = 1; i < captured_argc; i++) {
    if (captured_argv[i] != NULL && strcmp(captured_argv[i], target) == 0) {
      return 1; // found
    }
  }

  return 0; // not found
}

int compare(char *origin, char *checking_against, int count) {
  if (origin == NULL)
    return 1;

  if (strcmp(origin, checking_against) == 0) {
    return 0;
  }

  return 1;
}

int checking(char **checking_array) {
  for (int i = 1; i < captured_argc; i++) {           // Go through argv
    for (int x = 0; checking_array[x] != NULL; x++) { // Stop at NULL terminator
      if (compare(checking_array[x], captured_argv[i], x) == 0) {
        return 0;
      }
    }
  }

  return 1;
}

int handle_catch_flags(char **flags, void (*function)(void)) {
  if (function == NULL || flags == NULL || captured_argc < 2) {
    return 1;
  }

  if (checking(flags) != 0) {
    return 1;
  }

  function();
  return 0;
}

int handle_catch_options(char **options, void (*function)(void)) {
  if (function == NULL || options == NULL || captured_argc < 2) {
    return 1;
  }

  if (checking(options) != 0) {
    return 1;
  }

  function();
  return 0;
}

int handle_catch_oflag(struct feudc_type oflag, void (*function)(void)) {
  if (oflag.oflags == NULL || function == NULL || captured_argc < 2) {
    return 1;
  }

  for (int i = 0;
       oflag.oflags[i].option != NULL || oflag.oflags[i].flag != NULL; i++) {
    const char *opt = oflag.oflags[i].option;
    const char *flg = oflag.oflags[i].flag;

    int opt_ok = (opt == NULL) ? 1 : argv_contains(opt);
    int flg_ok = (flg == NULL) ? 1 : argv_contains(flg);

    if ((opt != NULL || flg != NULL) && opt_ok && flg_ok) {
      function();
      return 0;
    }
  }

  return 1;
}

feudc_type feudc = {
    .capture = handle_argument_capture,
    .flags = NULL,
    .options = NULL,
    .oflags = NULL,
    .catch_flags = handle_catch_flags,
    .catch_options = handle_catch_options,
    .catch_oflags = handle_catch_oflag,
};
