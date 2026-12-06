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

#ifndef FEUDC_H
#define FEUDC_H

#ifndef __cplusplus
#include <stdbool.h>
#endif

// Making specific flags for feudc
typedef struct {
  char *flag;
  bool enable_short;
  bool enable_long;
  void (*function)(void);
} feudc_flag;

typedef struct feudc_options {
  char **options;
  void (*function)(void);
  struct feudc_options *origin; // Uses the option from origin feudc_option
} feudc_options;

typedef struct feudc_type {
  // capture
  void (*capture)(
      int argc,
      char **argv); // capture the arguments passed so feudc can function

  // catch flags and options
  int (*catch_flags)(feudc_flag target_flag); // Catch flag specified
  int (*catch_options)(
      struct feudc_options target_options); // Catch options specified

  // oflags (option flags) and vflags (value "options" flags)
  int (*catch_oflags)(struct feudc_oflag oflag, void (*function)(void));
  int (*catch_vflags)(struct feudc_oflag vflag, void (*function)(char *));
} feudc_type;

#define END NULL /* The same as NULL, used on the end of char *[] */

extern feudc_type feudc;

#endif // FEUDC_H
