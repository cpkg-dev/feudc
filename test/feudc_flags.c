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
  feudc_flag hello_flags = {
      .flag = "hello",
      .enable_short = true,
      .enable_long = true,
      .function = print_hello,
  };

  feudc_flag bye_flags = {
      .flag = "bye",
      .enable_short = true,
      .enable_long = true,
      .function = print_goodbye,
  };

  // Only supports void functions, int functions don't work.
  feudc.catch_flags(hello_flags);
  feudc.catch_flags(bye_flags);

  return 0;
}
