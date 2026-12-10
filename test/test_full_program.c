#include "../include/feudc.h"
#include <stdio.h>

int usage(void) {
  puts("Usage: hello [option] <-/--flag>"
       "\n"
       "\t- --username= <username>"
       "\n"
       "\n");
  return 0;
}

int main(int argc, char **argv) {
  /* Capture unmodifed argc and argv */
  feudc.capture(argc, argv);

  /* Make a new feudc flag */
  feudc_flag hello_flag = {
      .flag = (char *[]){"help", "usage", END},
      .description = "Help command, shows the usage :3",
      .short_flag = true,
      .upper_case = false,
      .function.with_int = usage,
  };

  /* You can also catch all flags at once here */
  feudc.catch_all((feudc_flag[]){hello_flag});
}
