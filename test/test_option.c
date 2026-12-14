#include "../include/feudc.h"
#include <pwd.h>
#include <stdio.h>
#include <unistd.h>

int print_hello(void) {
  printf("Hello, User!\n");
  return 0;
}

void print_hello_user(void) {
  struct passwd *username = getpwuid(getuid());

  if (username == NULL) {
    fprintf(stderr, "Could not look up username\n");
    return;
  }

  printf("Hello, %s!\n", username->pw_name);
}

int main(int argc, char **argv) {
  /* Capture unmodifed argc and argv */
  feudc.capture(argc, argv);

  /* Make a new feudc flag */

  feudc_option hello_option = {
      .options = (char *[]){"hello", "good-day", END},
      .description = "The hello flag, say hello",
      .function.with_int = print_hello,
  };

  feudc_option hello_user_option = {
      .options = (char *[]){"user", END},
      .description = "The hello option (as a option), say hello",
      .origin = hello_flag,
      .function.with_void = print_hello_user,
  };

  /* Catch one set flag at a time */
  feudc.catch_option(hello_option);
  feudc.catch_option(hello_user_option);

  /* You can also catch all flags at once here */
  // feudc.catch_all((feudc_flag[]){hello_flag, END});
}
