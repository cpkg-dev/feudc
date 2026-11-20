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

| Functions                                                     | Action                                                     |
| :------------------------------------------------------------ | :--------------------------------------------------------- |
| `feudc.capture(int argc, char** argv)`                        | Install a package from the cpkg package registry to system |
| `char **feudc.flags`                                          | Removes a cpkg from your system                            |
| `char **feudc.options`                                        | Updates cpkg specified package on your system              |
| `feudc.catch_flags(char **flags, void (*function)(void))`     | Updates cpkg on your system and all cpkg packages          |
| `feudc.catch_options(char **options, void (*function)(void))` | Updates cpkg on your system and all cpkg packages          |

<br /> <br />

#### By the cpkg-team
