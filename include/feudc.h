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

#ifndef FEUDC_H
#define FEUDC_H

#ifndef __cplusplus
#include <stdbool.h>
#endif

/* include NULL pointer (done like this so i don't have to use stdio.h for only
 * NULL :3) */
#include <__stddef_null.h>

/* type definition for shells (autocompletion function) */
typedef enum { fish, bash, zsh } shell;

/* type definition for functions */
typedef union {
  void (*with_void)(void);
  int (*with_int)(void);
} function_t;

/* feudc option type definition */
typedef struct feudc_option {
  /* Options You want to check for */
  char **options;

  /* Add a description to your option (for shell completion) */
  char *description;

  /* Set an origin option for your option to check for before hand */
  struct feudc_option *option_origin;

  /* Function you want to execute if found */
  function_t function;
} feudc_option;

/* feudc flag type definition */
typedef struct feudc_flag {
  /* Flags You want to check for */
  char **flags;

  /* Add a description to your flag (for shell completion) */
  char *description;

  /* Use short flags (single dash, single fist char) */
  bool short_flag;

  /* short flag will use and upper-case of first char instead */
  bool upper_case;

  /* flags triggering from anywhere in the argv array this is
   * enabled unless you set it to false */
  bool any_location;

  /* Set the index of the flag (only works if any_location is set to false),
   * feudc will check that index if not NULL for your flag */
  int set_flag_index;

  /* The origin option that this flag should come after */
  struct feudc_option *option_origin;

  /* The origin flag that this flag should come after */
  struct feudc_flag *flag_origin;

  /* Function you want to execute if found */
  function_t function;
} feudc_flag;

typedef struct feudc_type {
  /* Capture unmodified argv and argc */
  int (*capture)(int passed_argc, char **passed_argv);

  /* Catch a feudc flag, and execute the function if found */
  int (*catch_flag)(feudc_flag target_flag);

  /* Catch a feudc flag, and execute the function if found */
  int (*catch_option)(feudc_option target_option);

  /* Catch all feudc types (feudc_flag, feudc_option, feudc_oflag, feudc_vflag)
   * at once */
  int (*catch_all)(feudc_flag flags[]);

  /* Generation of shell completion */
  int (*generate_shell_completion)(shell shells[]);
} feudc_type;

extern feudc_type feudc;
#define END NULL /* The same as NULL, used on the end of char *[] */

#endif // FEUDC_H
