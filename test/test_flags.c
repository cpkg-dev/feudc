#include "../include/feudc.h"
#include <stdio.h>

int print_hello(void) {
  printf("Hello, User!\n");
  return 0;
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
      .any_location = false,
      .function.with_int = print_hello,
  };

  /* Catch one set flag at a time */
  feudc.catch_flag(hello_flag);

  /* You can also catch all flags at once here */
  // feudc.catch_all((feudc_flag[]){hello_flag, END});
}
