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

void print_hello_user() { printf("Hello, User!\n"); }

void print_goodbye() {
  printf("Goodbye!\n");
  return;
}

int main(int argc, char **argv) {
  feudc.capture(argc, argv); // Unmodified

  // Set options that feudc will check for (when called to check for them)
  feudc_option hello_option = {
      .origin = NULL,
      .options = (char *[]){"hello", NULL},
      .function = print_hello,
  };

  // Only supports void functions, int functions don't work.
  feudc_option hello_user_option = {
      .origin = &hello_option,
      .options = (char *[]){"user", NULL},
      .function = print_hello_user,
  };

  feudc_option bye_option = {
      // .origin = NULL,
      .options = (char *[]){"bye", NULL},
      .function = print_goodbye,
  };

  // Run single catchs of options
  // feudc.catch_option(hello_option);
  // feudc.catch_option(hello_user_option);
  // feudc.catch_option(bye_option);

  // Catch multiple options, uses the FEUDC_LOCK.
  feudc.feudc_catch(
      NULL, (feudc_option[]){hello_option, hello_user_option, bye_option},
      (feudc_oflag){0}, (feudc_vflag){0});

  return 0;
}
