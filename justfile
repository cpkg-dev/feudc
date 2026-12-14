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
    
build-test-option: build-lib
    @ # Compile feudc options test file

    @echo "Compile the options test file"
    clang -Wall -Wextra -Wpedantic -O2 test/test_option.c build/libfeudc.a -o build/test_option

test: build-test-flag build-test-option
    @ # Test feudc with flags

    @echo "Testing feudc with flags"
    ./build/test_flag -h
    ./build/test_flag --hello

    ./build/test_flag -g
    ./build/test_flag --good-day
    
    @echo "Testing feudc with options"
    ./build/test_option_flag hello --user
    ./build/test_option_flag --hello --user    
    
    @echo "Testing feudc with options"
    ./build/test_option present
    ./build/test_option read storyboard
    
    # ./build/test_flag hello --user
    # ./build/test_flag hello --user
