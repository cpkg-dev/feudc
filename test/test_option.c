#include "../include/feudc.h"
#include <pwd.h>
#include <stdio.h>
#include <unistd.h>

int print_hello(void) {
  printf("Hello, User!\n");
  return 0;
}

void print_storyboard(void) {
  struct passwd *username = getpwuid(getuid());

  if (username == NULL) {
    fprintf(stderr, "Could not look up username\n");
    return;
  }

  printf("Hello, %s!\n", username->pw_name);
  printf("This is my story!\n");
}

int main(int argc, char **argv) {
  /* Capture unmodifed argc and argv */
  feudc.capture(argc, argv);

  /* Make a new feudc flag */

  feudc_option present_option = {
      .options = (char *[]){"present", "read", END},
      .description = "The present option, present a fact",
      .function.with_int = print_hello,
  };

  feudc_option storyboard_option = {
      .options = (char *[]){"storyboard", END},
      .description = "The storyboard option, present the storyboard",
      .option_origin = &present_option,
      .function.with_void = print_storyboard,
  };

  /* Catch one set flag at a time */
  feudc.catch_option(present_option);
  feudc.catch_option(storyboard_option);

  /* You can also catch all flags at once here */
  // feudc.catch_all((feudc_flag[]){hello_flag, END});
}
