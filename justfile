alias test := test-all

build:
    mkdir -p build/
    clang -shared -fPIC -o build/feudc.a src/feudc.c
    clang -O2 -Wall test/checking.c build/feudc.a -o build/checking

test-hello:
    # ./build/checking -h
    ./build/checking --hello

test-bye:
    # ./build/checking -b
    ./build/checking --bye

test-all: test-hello test-bye
