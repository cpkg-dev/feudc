% FEUDC(3) feudc Manual
% cpkg-team
% FEUDC Library Manual

# NAME

feudc - C argument parser

# SYNOPSIS

```c
#include <feudc.h>
```

# DESCRIPTION

`feudc` is a C argument parser. It captures command-line arguments and
dispatches configured flags and options to callbacks.

The library provides regular flags and options, option flags (`oflags`),
and value flags (`vflags`).

# FUNCTIONS

## Argument capture

`feudc.capture(int argc, char **argv)`
: Passes the program's argument count and argument vector to feudc.

## Flags and options

`feudc.flags = (char *[]){ ... };`
: Defines the flags to use with feudc.

`feudc.options = (char *[]){ ... };`
: Defines the options to use with feudc.

`feudc.catch_flags(char **flags, void *function)`
: Registers flags to trigger a function.

`feudc.catch_flags(char **flags, void *function)`
: Registers options to trigger a function.

## Option flags

An option flag allows an option to have flags.

```c
struct feudc_type command = { .oflags = 0 };
```

`feudc.set_oflags(feudc_type *feudc_varient, char *option, char *flag)`
: Sets an option flag. This is the preferred way to configure one.

`feudc.catch_oflags(command, void *function)`
: Registers an option flag to be captured by feudc.

## Value flags

A value flag is an option that accepts a value.

```c
struct feudc_type command = { .vflags = 0 };
```

`feudc.set_vflags(feudc_type *feudc_varient, char *option)`
: Sets a value flag. This is the preferred way to configure one.

`feudc.catch_vflags(command, void (*function)(char *))`
: Registers a value flag and a callback that receives its value.

# SEE ALSO

The project documentation is available at:
<https://github.com/cpkg-dev/feudc/blob/master/documentation/docs.md>

# AUTHORS

Written for C in C. Written for humans by humans.
By the cpkg-team.
