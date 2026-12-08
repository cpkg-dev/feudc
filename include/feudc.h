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

#include <stdlib.h>

// Making specific flags for feudc
typedef struct {
  char *flag;             // The flag you want to check for
  bool short_flag;        // If you want the flag to be found as "-[flag[0]]"
  bool long_flag;         // If you wan the flag to be found as "--[flag]"
  void (*function)(void); // The void function to run if flag found
} feudc_flag;

typedef struct feudc_option {
  char **options;              // The option your want to check for
  void (*function)(void);      // The function you want to run if found
  struct feudc_option *origin; // Uses the option from origin feudc_option
} feudc_option;

typedef struct {
  char *flag;
  bool short_flag;
  bool long_flag;
  // struct feudc_option *option;
  void (*function)(void);
} feudc_oflag;

typedef struct feudc_vflag {
  struct feudc_options *option;
  struct feudc_flags *flag;
  void (*function)(void);
} feudc_vflag;

typedef struct feudc_type {
  // capture
  void (*capture)(
      int argc,
      char **argv); // capture the arguments passed so feudc can function

  // catch flags and options
  int (*catch_flag)(feudc_flag target_flag); // Catch flag specified

  int (*catch_option)(
      struct feudc_option target_options); // Catch options specified

  // oflags (option flags) and vflags (value "options" flags)
  int (*catch_oflag)(feudc_oflag oflag);        // Catch oflags
  int (*catch_vflag)(struct feudc_vflag vflag); // Catch vflags

  // Catch all feudc varients at once
  int (*feudc_catch)(
      feudc_flag *target_flags, struct feudc_option *target_options,
      feudc_oflag target_oflags,
      struct feudc_vflag target_vflags); // Catch options specified
} feudc_type;

#define END NULL /* The same as NULL, used on the end of char *[] */
extern feudc_type feudc;

#endif // FEUDC_H
