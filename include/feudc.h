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

#include <errno.h>
#include <stdlib.h>

// Function type enum
typedef enum {
  none_func = 0,
  void_func,
  int_func,
  void_args_func,
  int_args_func,
} func_t;

// Making specific flags for feudc
typedef struct {
  char *flag;      // The flag you want to check for
  bool short_flag; // If you want the flag to be found as "-[flag[0]]"
  bool long_flag;  // If you wan the flag to be found as "--[flag]"

  // union for different functions
  union {
    void (*void_func)(void);
    int (*int_func)(void);
    void (*void_args_func)(char **);
    int (*int_args_func)(char **);
  } function;

  // Set function type from the func_t type definition
  func_t function_type;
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

extern feudc_type feudc;

// Macros
// Signature checks (note: char *[] in a parameter list has type char **)
#define FEUDC_IS_VOID_FN(fn)                                                   \
  __builtin_types_compatible_p(__typeof__(&(fn)), void (*)(void))
#define FEUDC_IS_INT_FN(fn)                                                    \
  __builtin_types_compatible_p(__typeof__(&(fn)), int (*)(void))
#define FEUDC_IS_VOID_ARGS_FN(fn)                                              \
  __builtin_types_compatible_p(__typeof__(&(fn)), void (*)(char **))
#define FEUDC_IS_INT_ARGS_FN(fn)                                               \
  __builtin_types_compatible_p(__typeof__(&(fn)), int (*)(char **))

#define FEUDC_IS_VALID_FN(fn)                                                  \
  (FEUDC_IS_VOID_FN(fn) || FEUDC_IS_INT_FN(fn) || FEUDC_IS_VOID_ARGS_FN(fn) || \
   FEUDC_IS_INT_ARGS_FN(fn))

#define FEUDC_SET_FUNC(TYPE, fn)                                               \
  .function_type = ((void)sizeof(char[FEUDC_IS_VALID_FN(fn) ? 1 : -1]),        \
                    FEUDC_IS_VOID_FN(fn)        ? void_func                    \
                    : FEUDC_IS_INT_FN(fn)       ? int_func                     \
                    : FEUDC_IS_VOID_ARGS_FN(fn) ? void_args_func               \
                                                : int_args_func),              \
  .function = __builtin_choose_expr(                                           \
      FEUDC_IS_VOID_FN(fn),                                                    \
      ((__typeof__(((TYPE){0}).function)){.void_func =                         \
                                              (void (*)(void))(void *)(fn)}),  \
      __builtin_choose_expr(                                                   \
          FEUDC_IS_INT_FN(fn),                                                 \
          ((__typeof__(((TYPE){0}).function)){                                 \
              .int_func = (int (*)(void))(void *)(fn)}),                       \
          __builtin_choose_expr(                                               \
              FEUDC_IS_VOID_ARGS_FN(fn),                                       \
              ((__typeof__(((TYPE){0}).function)){                             \
                  .void_args_func = (void (*)(char **))(void *)(fn)}),         \
              ((__typeof__(((TYPE){0}).function)){                             \
                  .int_args_func = (int (*)(char **))(void *)(fn)}))))

#define END NULL /* The same as NULL, used on the end of char *[] */

#endif // FEUDC_H
