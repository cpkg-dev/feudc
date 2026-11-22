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

#include "../include/feudc.h"
#include <stdio.h>

void print_hello(char *name) {
  printf("Hello %s!\n", name);
  return;
}

void print_goodbye(char *name) {
  printf("Goodbye %s!\n", name);
  return;
}

int main(int argc, char **argv) {
  feudc.capture(argc, argv); // Unmodified

  // Set up a vflag (value "option" flag)
  feudc.vflags = (char *[]){"hello", "bye", NULL};

  // Value taken from cli argument will be passed into function
  feudc.catch_vflags(feudc.vflags[0], (void *)(print_hello));
  feudc.catch_vflags(feudc.vflags[1], (void *)(print_goodbye));

  return 0;
}
