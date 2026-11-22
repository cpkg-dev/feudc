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

typedef struct feudc_type {
  // capture
  void (*capture)(
      int argc,
      char **argv); // capture the arguments passed so feudc can function

  // set
  char **flags;   // Set flags for feudc to look out for
  char **options; // Set options for feudc to look out for

  // oflags (option flags)
  struct oflags {
    char *option;
    char *flag;
  } *oflags;

  // vflags (value "options" flags)
  struct vflags {
    char *option;
    char *flag;
  } *vflags;

  // catch
  int (*catch_flags)(char **flags, // Catch a flag specifed in feudc.flags
                     void (*function)(void)); // execute a function

  int (*catch_options)(
      char **flags,            // Catch an option specified in feudc.options and
      void (*function)(void)); // execute a function

  int (*catch_oflags)(struct feudc_type oflag, void (*function)(void));

  int (*catch_vflags)(struct feudc_type vflag, void (*function)(void));

} feudc_type;

extern feudc_type feudc;

#endif // FEUDC_H
