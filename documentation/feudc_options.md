## feudc options

Now time to set some options, this is simple in feudc is very similar to setting flags in feudc.

Here is the code snippit we will be going through this time:

```c
#include <feudc.h>

void print_hello() {
  printf("Hello, User!\n");
  return;
}

int main(int argc, char **argv) {
    feudc.capture(argc, argv);

    feudc.options = (char *[]){"hello", "h", NULL};
    feudc.catch_options((char *[]){feudc.options[0], feudc.options[1], NULL}, print_hello);

    return 0;
}
```

Since we have already gone through similar code before in the last example, this time we will only go through the new stuff.

1. Line 1: `feudc.options = (char *[]){"hello", "h", NULL};`.

This line sets a list of string literals, these string literals are the options that get passed into feudc to be used later on during the catching - just like in `feudc.flags;`.
<br />

2. Line 2: `feudc.catch_options((char *[]){feudc.options[0], feudc.options[1], NULL}, print_hello);`.

This line takes in 2 parameters, the array of string literals options that could be in `argv` and the function that will be ran if one is found. This will catch the options you pass in and run the function when it's found.
<br />

### Compile time

Now compile your example program like this:

```sh
clang main.c -lfeudc -o main
```

Make sure you include the `-lfeudc`. This links in the feudc library so your program can use it.

When you run it you should get this output:

```sh
> ./main hello
Hello, User!
```

Next up we'll see how to set some oflags for feudc. [Next Page](/documentation/feudc_oflags.md)
