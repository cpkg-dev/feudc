alias test := test-all
alias clean := clean-up

build:
    mkdir -p build/
    clang -shared -fPIC -o build/feudc.a src/feudc.c

    clang -O2 -Wall test/checking_flags.c build/feudc.a -o build/checking_flags
    clang -O2 -Wall test/checking_options.c build/feudc.a -o build/checking_options
    clang -O2 -Wall test/checking_options_and_flags.c build/feudc.a -o build/checking_options_and_flags

test-hello-flag:
    # ./build/checking -h
    ./build/checking_flags --hello

test-bye-flag:
    # ./build/checking -b
    ./build/checking_flags --bye

test-hello:
    ./build/checking_options --hello

test-bye:
    ./build/checking_options --bye

test-hello-all:
    ./build/checking_options_and_flags hello --now

test-bye-all:
    ./build/checking_options_and_flags bye --now
    
test-all: test-hello-flag test-bye-flag test-hello test-bye test-hello-all test-bye-all

clean-up:
    rm -r build/
