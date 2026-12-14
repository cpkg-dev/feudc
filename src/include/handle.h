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

#ifndef HANDLE_H
#define HANDLE_H

/* Include feudc header for types */
#include "../../include/feudc.h"

/* Handle catch flag */
int handle_catch_flag(feudc_flag target_flag);

/* Handle catch option */
int handle_catch_option(feudc_option target_option);

/* Handle catch all feudc types */
int handle_catch_all(feudc_flag flags[]);

/* Handle shell completion */
int handle_generate_shell_completion(shell shells[]);

#endif // HANDLE_H
