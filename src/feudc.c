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
#include "include/feudc_internal.h"
#include <stdio.h>
#include <string.h>

// Store unmodified argc and argv
int captured_argc = 0;
char **captured_argv = NULL;

void handle_argument_capture(int argc, char **argv) {
  captured_argc = argc;
  captured_argv = argv;

  return;
}

// Catch set flags in feudc.flags
int handle_catch_flags(char **flags, void (*function)(void)) {
  if (function == NULL || flags == NULL || captured_argc < 2) {
    return 1;
  }

  if (check_array(flags, captured_argc) != 0) {
    return 1;
  }

  function();
  return 0;
}

// Catch set options in feudc.options
int handle_catch_options(char **options, void (*function)(void)) {
  if (function == NULL || options == NULL || captured_argc < 2) {
    return 1;
  }

  if (check_array(options, captured_argc) != 0) {
    return 1;
  }

  function();
  return 0;
}

// Working with oflags
void handle_set_oflags(struct feudc_type *feudc_varient, const char *option,
                       const char *flag) {
  feudc_varient->oflags[0] = (char *)option;
  feudc_varient->oflags[1] = (char *)flag;
  feudc_varient->oflags[2] = NULL;
}

int handle_catch_oflag(struct feudc_type feudc_varient,
                       void (*function)(void)) {
  if (feudc_varient.oflags[0] == NULL || feudc_varient.oflags[1] == NULL ||
      captured_argv == NULL || captured_argc < 2) {
    return 1;
  }

  for (int i = 1; i + 1 < captured_argc; i++) {
    if (captured_argv[i] == NULL || captured_argv[i + 1] == NULL) {
      continue;
    }

    if (compare(captured_argv[i], feudc_varient.oflags[0]) == 0 &&
        compare(captured_argv[i + 1], feudc_varient.oflags[1]) == 0) {
      function();
      return 0;
    }
  }

  return 1;
}

// Working with vflags
void handle_set_vflags(struct feudc_type *feudc_varient, const char *option) {
  feudc_varient->vflags[0] = (char *)option;
  feudc_varient->vflags[1] = NULL;
}

int handle_catch_vflags(struct feudc_type feudc_varient,
                        void (*function)(char *)) {
  if (feudc_varient.vflags[0] == NULL || captured_argv == NULL ||
      captured_argc < 2) {
    return 1;
  }

  /* check for these cases
   *
   * option="string"
   * option=string
   *
   * option = "string"
   * option = string
   */

  char *passing_variable = NULL;

  for (int i = 0; i < captured_argc; i++) {
    if (captured_argv[i + 1] == NULL)
      return 1;

    if (compare(feudc_varient.vflags[0], captured_argv[i + 1]) == 0) {
      passing_variable = feudc_varient.vflags[0];

      // find = in captured_argv
      if (find("=", captured_argv[i + 2]) == 0) {
        passing_variable = captured_argv[i + 3];
        break;
      }
    }
    // printf("%s:%s\n", captured_argv[i + 1], feudc_varient.vflags[0]);
  }

  function(passing_variable);
  return 0;
}

// Default values for feudc
feudc_type feudc = {
    .capture = handle_argument_capture,

    .flags = NULL,
    .options = NULL,

    .catch_flags = handle_catch_flags,
    .catch_options = handle_catch_options,

    .oflags = NULL,
    .set_oflags = handle_set_oflags,
    .catch_oflags = handle_catch_oflag,

    .vflags = NULL,
    .set_vflags = handle_set_vflags,
    .catch_vflags = handle_catch_vflags,

};
