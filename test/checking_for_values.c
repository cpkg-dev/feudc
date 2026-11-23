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
  struct feudc_type hello_command = {.vflags = 0};
  feudc.set_vflags(&hello_command, "hello");

  struct feudc_type goodbye_command = {.vflags = 0};
  feudc.set_vflags(&goodbye_command, "bye");

  // Value taken from cli argument will be passed into function
  feudc.catch_vflags(hello_command, print_hello);
  feudc.catch_vflags(goodbye_command, print_goodbye);

  return 0;
}
