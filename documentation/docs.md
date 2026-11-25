## feudc Docs

Using feudc for thr first time?

Using feudc is simple and intuitive as everything you need is fit into a struct called `feudc` that can be called at any time.

Here I will walk you through how to use feudc and show you the syntax of the library.

### Capturing cli arguments

First of all, capturing cli arguments.

In feudc, in-order to function correctly all cli arguments need to be passed into feudc to be stored if and when they are needed.

To be able to do this you can use the `feudc.capture()` function:

```c
#include <feudc.h>

int main(int argc, char **argv) {
    feudc.capture(argc, argv);
    return 0;
}
```

Lets break down each line.

1. Line 1: This includes the feudc header into your main.c file, this allows you access to all the feudc functions and variables you may need.

```c
#include <feudc.h>
```

2. Line 2: This is the start of your main function in C, the 2 parameters are a integer representing the amount of arguments passed `int argc`.
   The other is a array of string literals `char *` which store all your passed arguments `char **argv` (can also be passed as `char *argv[]` they are the same)

```c
int main(int argc, char **argv)
```

3. Line 3: The capture line, this is a feudc function that passes the unmodified (IMPORTANT THESE ARE NOT MODIFIED BEFORE HAND) arguments into feudc to be used later on. These are stored in local variables for the library so after they are captured you can manipulate the original if needed.

```c
feudc.capture(argc, argv);
```

4. Line 4: Return 0. As the main function is a int, this means we need to have an integer return value, we return 0 as the program ran successfully, if not we would have returned 1 or a different integer instead.

```c
return 0;
```

Next we will see how to set flags for feudc to look for to execute a selected function. [Next Page](/documentation/setting_catching_flags.md)
