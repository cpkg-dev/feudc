build:
    mkdir -p build/
    clang -shared -fPIC -o build/feudc.a src/feudc.c
    clang -O2 -Wall test/checking.c build/feudc.a -o build/checking

test-hello:
    ./build/checking --hello
    # ./build/checking -h

test-bye:
    ./build/checking --bye
    # ./build/checking -b

