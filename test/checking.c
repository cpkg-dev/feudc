#include "../include/feudc.h"
#include <stdio.h>

void print_hello() {
  printf("Hello, World!\n");
  return;
}

void print_goodbye() {
  printf("Goodbye!\n");
  return;
}

int main(void) {
  feudc.flags = (char *[]){"--help", "-h", NULL};

  // Only supports void functions, int currently doesnt work.
  feudc.catch_flags((char *)(feudc.flags[1]), print_hello);
  feudc.catch_flags((char *)(feudc.flags[1]), print_goodbye);

  return 0;
}
