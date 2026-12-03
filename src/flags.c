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

// Catch set flags in feudc.flags
int handle_catch_flags(feudc_flag target_flag) {
  if (target_flag.flag == NULL || target_flag.flag[0] == '\0' ||
      captured_argv == NULL || captured_argc < 2) {
    return 1;
  }

  for (int i = 1; i < captured_argc; i++) {
    if (captured_argv[i] == NULL) {
      continue;
    }

    bool matched = false;
    char buffer[2048];

    if (target_flag.enable_long) {
      int written = snprintf(buffer, sizeof(buffer), "--%s", target_flag.flag);
      if (written > 0 && (size_t)written < sizeof(buffer) &&
          compare(buffer, captured_argv[i]) == 0) {
        matched = true;
      }
    }

    if (!matched && target_flag.enable_short) {
      int written =
          snprintf(buffer, sizeof(buffer), "-%c", target_flag.flag[0]);
      if (written > 0 && (size_t)written < sizeof(buffer) &&
          compare(buffer, captured_argv[i]) == 0) {
        matched = true;
      }
    }

    if (matched) {
      if (target_flag.function == NULL)
        return 0;

      target_flag.function();
      return 0;
    }
  }

  return 1;
}
