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

  // Set up a oflag (option flag)

  // Set the option and its flags
  struct oflag hello_list[] = {{"hello", "--now"}};
  struct oflag bye_list[] = {{"bye", "--now"}};

  // Set full commands from list
  feudc_type hello_command = {.oflags = hello_list};
  feudc_type bye_command = {.oflags = bye_list};

  printf("option: %s | flags: %s\n", hello_command.oflags[0].option,
         hello_command.oflags[0].flag);

  printf("option: %s | flags: %s\n", bye_command.oflags[0].option,
         bye_command.oflags[0].flag);

  return 0;
}
