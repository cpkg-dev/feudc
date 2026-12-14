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

  feudc_flag hello_flag = {
      .flags = (char *[]){"hello", "good-day", END},
      .description = "The hello flag, say hello",
      .short_flag = true,
      .upper_case = false,
      .any_location = true,
      .function.with_int = print_hello,
  };

  feudc_flag hello_user_flag = {
      .flags = (char *[]){"user", END},
      .description = "The hello flag (in set location), say hello",
      .short_flag = true,
      .upper_case = false,
      .any_location = false,
      .set_flag_index = 1, /* ./test_flag[0] hello[1] --user[2] */
      .function.with_void = print_hello_user,
  };

  /* Catch one set flag at a time */
  feudc.catch_flag(hello_flag);
  feudc.catch_flag(hello_user_flag);

  /* You can also catch all flags at once here */
  // feudc.catch_all((feudc_flag[]){hello_flag, END});
}
