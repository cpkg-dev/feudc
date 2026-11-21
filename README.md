# feudc

The C argument parser.<br />Written for C in C. No LLM/Ai/Code agents. Written for humans by a human.

### Installing feudc

First, the dependecies for feudc.<br />Here is all the things
currently you need to install feudc.

You need:

- A C compiler (We reccomend clang as it's the compiler we use during development)
- just
- A Linux System (Other UNIX or UNIX-like systems haven't been tested currently but should be fully working)

### Building from source:

#### Building and installing using Just:

```bash
# Clone the repository
git clone https://github.com/cpkg-dev/feudc.git
cd feudc

# Build feudc
just build

# Install feudc on your system
# Run as superuser with sudo, doas, etc
just install # You will be prompted for super user when needed
```

### feudc functions:

| Functions                                                            | Action                                                 |
| :------------------------------------------------------------------- | :----------------------------------------------------- |
| `feudc.capture(int argc, char** argv)`                               | Pass in argc and argv to be used by feudc              |
| `char **feudc.flags`                                                 | Passing flags you want to use into feudc               |
| `char **feudc.options`                                               | Passing options you want to use into feudc             |
| `feudc.catch_flags(char **flags, void (*function)(void))`            | Catch flags and run function once found                |
| `feudc.catch_options(char **options, void (*function)(void))`        | Catch options and run function once found              |
| `struct oflag list[] = {{char *, char *}, {NULL, NULL}}`             | Passing options and flags you want into an oflag       |
| `feudc_type command = {.oflag = list}`                               | Create an oflag command to be passed and checked later |
| `feudc.catch_oflags(struct feudc_type oflag, void (*function)(void)` | Catch options and flags in an oflag                    |

More documentation on each section of feudc can be found here. [Feudc documentation](https://github.com/cpkg-dev/feudc.git/blob/master/documentation/start.md)

<br /> <br />

#### By the cpkg-team
