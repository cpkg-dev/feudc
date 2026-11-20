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
  feudc.flags = (char *[]){"--hello", "-h", "--bye", "-b", NULL};

  // Only supports void functions, int currently doesnt work.
  feudc.catch_flags((char *[]){feudc.flags[0], feudc.flags[1], NULL},
                    print_hello);

  feudc.catch_flags((char *[]){feudc.flags[2], feudc.flags[3], NULL},
                    print_goodbye);

  return 0;
}
