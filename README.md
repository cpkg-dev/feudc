# feudc

The C argument parser.<br />Written for C in C. No LLM/Ai/Code agents. Written for humans by a human.

### Installing feudc

First, the dependecies for feudc.<br />Here is all the things
currently you need to install feudc.

You need:

- A C compiler (clang, gcc, cc)
- Make
- A Linux System (Other UNIX or UNIX-like systems haven't been tested currently but should be fully working, adapt install locations in `Makefile` if not)

### Building from source:

#### Building and installing with Make:

```sh
# Clone the repository
git clone https://github.com/cpkg-dev/feudc.git
cd feudc

# Build feudc
make build

# Install feudc on your system
# Running as superuser with sudo, doas, etc
sudo make install

# Uninstall with superuser
sudo make remove
```

<br /> <br />

#### By the cpkg-team
