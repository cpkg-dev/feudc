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

#include "include/feudc_internal.h"
#include <string.h>

int compare(char *origin, char *check_against) {
  if (origin == NULL)
    return 1;

  if (strcmp(origin, check_against) == 0) {
    return 0;
  }

  return 1;
}

int check_array(char **array, int count_max) {
  for (int i = 1; i < count_max; i++) {      // Go through argv
    for (int x = 0; array[x] != NULL; x++) { // Stop at NULL terminator
      if (compare(array[x], captured_argv[i]) == 0) {
        return 0;
      }
    }
  }

  return 1;
}
