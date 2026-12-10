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
#include <stdio.h>

int handle_catch_flag(feudc_flag flag) {
  /* Check essential parts of flag passed have values */
  if (flag.flag == NULL || flag.flag[0] == NULL || stored_argv == NULL ||
      stored_argc == 1) {
    return 1;
  }

  /* Return functions output */
  return flag.function.with_int();
}
