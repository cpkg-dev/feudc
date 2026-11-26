## feudc oflags

In feudc, `oflags` or `option flags` are similar to options but they can take flags to execute a function instead.
oflags syntax are a little more complicated and below I will show you the prefered way to write oflags by cpkg-team. (other ways may work but the library was designed around the way shown below).

Here is the code snippit we will be going through this time:

```c
#include <feudc.h>

void print_hello() {
  printf("Hello, User!\n");
  return;
}

int main(int argc, char **argv) {
    feudc.capture(argc, argv);

    struct feudc_type hello_command = {.oflags = 0};
    feudc.set_oflags(&hello_command, "hello", "--now");

    feudc.catch_oflags(hello_command, print_hello);
    return 0;
}
```

### Compile time

Now compile your example program like this:

```sh
clang main.c -lfeudc -o main
```

Make sure you include the `-lfeudc`. This links in the feudc library so your program can use it.

When you run it you should get this output:

```sh
> ./main hello --now
Hello, User!
```

Next up we'll see how to set some oflags for feudc. [Next Page](/documentation/feudc_oflags.md)
