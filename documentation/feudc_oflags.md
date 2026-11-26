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

Just like before we will only go through the new lines which were added/changed, step by step.

1. Line 1: This line makes a command (feudc varient) to store your oflags in, this is done like this so if you have multiple oflags they can do seperate things.

```c
struct feudc_type hello_command = {.oflags = 0};
```

We initally set the oflags to `0` to allow us to set up to 2 values in the next line.

2. Line 2: This function allows you to bind your option and flag to your new feudc instance.

```c
feudc.set_oflags(&hello_command, "hello", "--now");
```

Here we set the `command` (feudc varient), the `option` and the `flag`.

3. Line 3: The next line catches the oflag if seen in our `captured argv`.

```c
feudc.catch_oflags(hello_command, print_hello);
```

In this function you specify the `command` (feudc varient) and the function you want to run if it is found.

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

Next up we'll see how to set some vflags for feudc. [Next Page](/documentation/feudc_vflags.md)
