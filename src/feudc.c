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
#include <string.h>

// Store unmodified argc and argv
int captured_argc = 0;
char **captured_argv = NULL;

void handle_argument_capture(int argc, char **argv) {
  captured_argc = argc;
  captured_argv = argv;

  return;
}

// Working with vflags
int handle_catch_vflag(struct feudc_vflag target_vflags) { return 0; }

// Default values for feudc
feudc_type feudc = {
    .capture = handle_argument_capture,

    .catch_flag = handle_catch_flag,
    .catch_option = handle_catch_option,

    // .feudc_catch = handle_feudc_catch,

    .catch_oflag = handle_catch_oflag,
    .catch_vflag = handle_catch_vflag,
};
