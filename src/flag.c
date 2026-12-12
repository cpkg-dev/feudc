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
#include "include/vector_array.h"
#include <ctype.h>
#include <stdio.h>

int handle_catch_flag(feudc_flag flag) {
  /* Check essential parts of flag passed have values */
  if (flag.flags == NULL || flag.flags[0] == NULL || stored_argv == NULL ||
      stored_argc == 1) {
    return 1;
  }

  /* Get number of flags in flag.flags array */
  int flag_number = 0;

  /* Array built flags */
  StringVec build_flags;
  vec_init(&build_flags);

  for (int flags = 0; flag.flags[flags] != NULL; flags++) {
    ++flag_number;
  }

  /* TEMP: print number of flags passed */
  // printf("%d\n", flag_number);

  /* Setting short flag if set */
  if (flag.short_flag == true) {
    for (int i = 0; i < flag_number; i++) {
      char buffer[512];
      char sflag = '\0';

      /* Check if upper was enabled */
      if (flag.upper_case == true)
        sflag = (char)toupper((unsigned char)flag.flags[i][0]);
      else
        sflag = flag.flags[i][0];

      snprintf(buffer, sizeof(buffer), "-%c", sflag);
      vec_push(&build_flags, buffer);
    }
  }

  /* Print out the string vector */
  bool found = false;

  for (size_t i = 0; i < build_flags.size || found == false; i++) {
    if (build_flags.items[i] == NULL)
      return 1;

    // printf("[%zu] %s\n", i, build_flags.items[i]);
    if (compare(build_flags.items[i], stored_argv[i + 1]) == 0)
      found = true;
  }

  /* Free the string vector */
  vec_free(&build_flags);

  /* Return 0 if the function hasn't been specified */
  if (flag.function.with_int == NULL || flag.function.with_void == NULL)
    return 0;

  /* Return functions output */
  return flag.function.with_int();
}
