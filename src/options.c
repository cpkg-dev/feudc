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

// Catch set options in feudc.options
int handle_catch_option(struct feudc_option target_options) {
  if (target_options.options == NULL || captured_argc < 2) {
    return 1;
  }

  if (check_array(target_options.options, captured_argc) != 0) {
    return 1;
  }

  // printf("%s\n", target_options.origin->options[0]);

  if (target_options.function == NULL)
    return 0;

  target_options.function();
  return 0;
}
