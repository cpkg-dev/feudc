build-lib:
    make build

build-hello: build-lib
    @ # Compile feudc example program hello
    @echo "Compile feudc example program: hello"

    clang -Wall -O2 test/test_full_program.c build/libfeudc.a -o build/hello

build-test-flag: build-lib
    @ # Compile feudc flags test file

    @echo "Compile the flag test file"
    clang -Wall -Wextra -Wpedantic -O2 test/test_flags.c build/libfeudc.a -o build/test_flag


test: build-test-flag
    @ # Test feudc with flags

    @echo "Testing feudc with raw flags"
    ./build/test_flag -h
    ./build/test_flag --hello

    ./build/test_flag -g
    ./build/test_flag --good-day
    
    ./build/test_flag hello --good-day
    ./build/test_flag --hello --good-day
    
    
    @echo "Testing feudc with flags (With oflags and vflags)"
    # ./build/test_oflag hello --user
    # ./build/test_vflag --hello "Asaki"
