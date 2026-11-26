## feudc vflags

In feudc, `vflags` or value `option` flags are similar to `oflags` but they can take values to execute a function instead.

Here is the code snippit we will be going through this time:

```c
#include <feudc.h>

void print_hello(char *name) {
  printf("Hello, %s!\n", name);
  return;
}

int main(int argc, char **argv) {
    feudc.capture(argc, argv);

    struct feudc_type hello_command = {.vflags = 0};
    feudc.set_vflags(&hello_command, "hello");

    feudc.catch_vflags(hello_command, print_hello);

    return 0;
}
```

### Code explanation

1. Line 1: Just like before with oflags, with vflags we create a `command` (feudc varient) for our option to be speficied in.

```c
struct feudc_type hello_command = {.vflags = 0};
```

2. Line 2: Next again like oflags we set our option by passing in our command and the string literal for our option we want.

```c
feudc.set_vflags(&hello_command, "hello");
```

3. Line 3: In this final new line we set the catch command to check through the `captured_argv` for the option, if found it will look in the next argument for `=` if cound the argument after will be the value passed (as a string literal `char *`).

```c
feudc.catch_vflags(hello_command, print_hello);
```

### Compile time

Now compile your example program like this:

```sh
clang main.c -lfeudc -o main
```

Make sure you include the `-lfeudc`. This links in the feudc library so your program can use it.

When you run it you should get this output:

```sh
> ./main hello = "Noticxs"
Hello, Noticxs!
```

Currently doing the following:

```sh
> ./main hello "Noticxs"
```

Still returns `Hello, Noticxs!`, as if no value is specified with a `=` it will use the next argument in `captured_argv`.

### !This may be changed in later releases so DO NOT rely on this as a feature!

Next up we'll see how to set some vflags for feudc. [Next Page](/documentation/feudc_vflags.md)
