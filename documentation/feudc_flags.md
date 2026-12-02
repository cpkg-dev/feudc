## feudc flags

Now setting and catching flags.
In this is simple in feudc and only requires a single line to pass in all the flags you want to have for your program.

Here is the code snippit we will be going through this time:

```c
#include <feudc.h>

void print_hello() {
  printf("Hello, User!\n");
  return;
}

int main(int argc, char **argv) {
    feudc.capture(argc, argv);

    feudc_flag hello_flags = {
        .flag = "hello",
        .enable_short = true,
        .enable_long = true,
    };

    feudc.catch_flags(hello_flags, print_hello);

    return 0;
}
```

This may look complicated but its simple when you break it down like we will now.

1. Line 1: As before we are including the `feudc` header so we can use its functions and variables.

```c
#include <feudc.h>
```

<br />

2. Line 2: Continuing we are also still making our int main function and recieving the `int argc` and `char **argv` parameters to be captured and used later on.

```c
int main(int argc, char **argv)
```

<br />

3. Line 3: We continue by capturing the unmodified `argc` and `argv` that we just got from the main function.

```c
feudc.cpature(argc, argv);
```

<br />

4. Line 4: Now the new parts, on this line we set all the flags we want feudc to have and look for when its told to run the capture. We will break down each part here.

Here is the full line:

```c
feudc_flag hello_flags = {
    .flag = "hello",
    .enable_short = true,
    .enable_long = true,
};
```

Now first the function itself, the function struct that a range of flags, 1 string literal (which is the flag), and 2 boolean values, 1 for enabling long mode (the full flag as "--{flag}") and 1 to enable short mode (which uses the first character of the flag "-{flag[0]}")

<br />

5. Line 5: Now the flag capture, this is a int function similar to the main function. `feudc.catch_flags()` takes in all flags you want to check for then if found executes the function you pass into it (The function must be a `void` function).

```c
feudc.catch_flags(hello_flag, print_hello);
```

<br /> In this snippit we see that we have another array of string literals, this array is where we set which flags we want to be present to allow the function to run. As you can read it uses the same `hello_flag` as before and pass it into the `catch_flags` function.

<br />

6. Line 6: The return, as usual we return 0.

The function we skipped through earlier `print_hello()` simply prints out "Hello!" to the console/terminal we are running the porgram in, and was not worth going through as it is very simple.

### Compile time

Now compile your example program like this:

```sh
clang main.c -lfeudc -o main
```

Make sure you include the `-lfeudc`. This links in the feudc library so your program can use it.

When you run it you should get this output:

```sh
> ./main --hello
Hello, User!
```

Next we will see how to use options in feudc and run a function. [Next Page](/documentation/feudc_options.md)
