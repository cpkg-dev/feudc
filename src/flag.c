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
#include "include/function.h"
#include "include/handle.h"
#include "include/internal.h"
#include "include/string_vector.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

StringVec mk_flag(feudc_flag target_flag) {
  /* Array built flags */
  StringVec build_flags;
  vec_init(&build_flags);

  char buffer[512];

  /* Setting normal length flag */
  char lflag[512];

  for (int i = 0; target_flag.flags[i] != NULL; i++) {
    if (target_flag.upper_case == true) {
      size_t len = strlen(target_flag.flags[i]);
      if (len >= sizeof(lflag)) {
        len = sizeof(lflag) - 1;
      }
      lflag[i] = (char)toupper((unsigned char)target_flag.flags[i][0]);
      lflag[len] = '\0';
    } else {
      snprintf(lflag, sizeof(lflag), "%s", target_flag.flags[i]);
    }

    /* Push finished flag buffer to string vector */
    snprintf(buffer, sizeof(buffer), "--%s", lflag);
    vec_push(&build_flags, buffer);

    /* Setting short flag if set */
    if (target_flag.short_flag == true) {
      char sflag = '\0';

      /* Check if upper was enabled */
      if (target_flag.upper_case == true)
        sflag = (char)toupper((unsigned char)target_flag.flags[i][0]);
      else
        sflag = target_flag.flags[i][0];

      snprintf(buffer, sizeof(buffer), "-%c", sflag);
      vec_push(&build_flags, buffer);
    }
  }

  return build_flags;
}

int handle_catch_flag(feudc_flag target_flag) {
  /* Check essential parts of flag passed have values */
  if (target_flag.flags == NULL || target_flag.flags[0] == NULL ||
      stored_argv == NULL || stored_argc == 1) {
    return 1;
  }

  /* Build flags for later comparison */
  StringVec build_flags = mk_flag(target_flag);

  /* Print out the string vector */
  bool found = false;

  // for (size_t i = 0; i < build_flags.size && !found; i++) {
  //   if (build_flags.items[i] == NULL) {
  //     vec_free(&build_flags);
  //     return 1;
  //   }

  //   for (size_t j = 1; stored_argv[j] != NULL; j++) {

  //     /* Check if the any location flagh is set to false */
  //     if (target_flag.any_location == false) {
  //       /* Check if the index was set or default to 1 */
  //       int arg_index =
  //           (target_flag.flags != NULL) ? target_flag.set_flag_index : 1;

  //       if (build_flags.items[i] != NULL && stored_argv[arg_index] != NULL &&
  //           compare(build_flags.items[i], stored_argv[arg_index]) == 0) {
  //         found = true;
  //         break;
  //       } else {
  //         found = false;
  //         break;
  //       }
  //     }

  //     if (target_flag.flag_origin != NULL) {
  //       printf("flag: %s\n", target_flag.flag_origin->flags[0]);
  //     }

  //     /* If find the flag then escape to the function runner */
  //     if (compare(build_flags.items[i], stored_argv[j]) == 0) {
  //       found = true;
  //       break;
  //     }
  //   }
  // }

  /* Free the string vector */
  vec_free(&build_flags);

  /* Do not invoke callback if flag was not passed */
  if (!found) {
    return 1;
  }

  /* Run specified function */
  handle_function_run(target_flag.function);

  return 0;
}
