## Setting and catching options

Now time to set some options, this is simple in feudc is very similar to setting flags in feudc.

Here is the code snippit we will be going through this time:

```c
#include <feudc.h>

void print_hello() {
  printf("Hello!\n");
  return;
}

int main(int argc, char **argv) {
    feudc.capture(argc, argv);

    feudc.options = (char *[]){"hello", "h", NULL};
    feudc.catch_options((char *[]){feudc.options[0], feudc.options[1], NULL}, print_hello);

    return 0;
}
```

Next up we'll see how to set some options for feudc to look for to run a function instead. [Next Page](/documentation/setting_catching_options.md)
