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
#include <threads.h>

void print_hello() {
  printf("Hello!\n");
  return;
}

void print_goodbye() {
  printf("Goodbye!\n");
  return;
}

int main(int argc, char **argv) {
  feudc.capture(argc, argv); // Unmodified

  // Set up a oflag (option flag)

  // Set the option and its flags
  struct feudc_type hello_command = {.oflags = 0};
  feudc.set_oflags(&hello_command, "hello", "--now");
  // hello_command.oflags = (char *[]){"hello", "--now", NULL};

  // struct feudc_type bye_command;
  // bye_command.oflags = (char *[]){"bye", "--now", NULL};

  // Set full oflags from list

  // Catch oflags (if passed)
  feudc.catch_oflags(hello_command, print_hello);
  // feudc.catch_oflags(bye_command, print_goodbye);

  return 0;
}
