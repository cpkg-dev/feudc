### Capturing cli arguments

First of all, capturing cli arguments.

In feudc, in-order to function correctly all cli arguments need to be passed into feudc to be stored if and when they are needed.

To be able to do this you can use the feidc.capture() function:

```c
#include <feudc.h>

int main(int argc, char **argv) {
    feudc.capture(argc, argv);
    return 0;
}
```
