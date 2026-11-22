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
#include <string.h>

int captured_argc = 0;
char **captured_argv = NULL;

void handle_argument_capture(int argc, char **argv) {
  captured_argc = argc;
  captured_argv = argv;

  return;
}

int compare(char *origin, char *checking_against) {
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
      if (compare(checking_array[x], captured_argv[i]) == 0) {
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

    function();
  }

  return 1;
}

int handle_catch_vflags(char *vflag, void (*function)(char *)) {
  function(vflag);
  return 0;
}

feudc_type feudc = {
    .capture = handle_argument_capture,
    .flags = NULL,
    .options = NULL,
    .oflags = NULL,
    .catch_flags = handle_catch_flags,
    .catch_options = handle_catch_options,
    .catch_oflags = handle_catch_oflag,
    .catch_vflags = handle_catch_vflags,
};
