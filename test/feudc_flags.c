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

  // Set flags that feudc will check for (when called to check for them)
  feudc_flags hello_flags;
  hello_flags.flags = (char *[]){"-h", "--hello", END};

  feudc_flags bye_flags;
  bye_flags.flags = (char *[]){"-b", "--bye", END};

  // Only supports void functions, int functions don't work.
  feudc.catch_flags(hello_flags, print_hello);
  feudc.catch_flags(bye_flags, print_goodbye);

  // Still usable syntax (Above is preffered method)
  //
  // feudc.flags.flags = (char *[]){"-h", "--hello", NULL};
  // feudc.catch_flags(feudc.flags, print_hello);

  return 0;
}
