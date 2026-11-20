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

  // Set options that feudc will check for (when called to check for them)
  feudc.options = (char *[]){"hello", "bye", NULL};

  // Only supports void functions, int functions don't work.
  feudc.catch_options((char *[]){feudc.options[0], NULL}, print_hello);

  feudc.catch_options((char *[]){feudc.options[1], NULL}, print_goodbye);

  return 0;
}
