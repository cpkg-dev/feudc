/*
 * feudc a argument parser for C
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
#include "include/handle.h"
#include "include/internal.h"
// #include "stdio.h"

// Globally used stored argc and argv
int stored_argc;
char **stored_argv;

// Handle capture
int handle_capture(int passed_argc, char **passed_argv) {
  stored_argc = passed_argc;
  stored_argv = passed_argv;

  return 0;
}

// Initialise feudc
feudc_type feudc = {
    .capture = handle_capture,
    .catch_flag = handle_catch_flag,
    .catch_option = handle_catch_option,
    .catch_all = handle_catch_all,
    .generate_shell_completion = handle_generate_shell_completion,
};
