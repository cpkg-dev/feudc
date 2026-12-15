build-lib:
    make build

build-hello: build-lib
    @ # Compile feudc example program hello
    @echo "Compile feudc example program: hello"

    clang -Wall -O2 test/test_full_program.c build/libfeudc.a -o build/hello

build-test-flag: build-lib
    @ # Compile feudc flags test file

    @echo "Compile the flag test file"
    clang -Wall -Wextra -Wpedantic -O2 test/test_flag.c build/libfeudc.a -o build/test_flag
    
build-test-option: build-lib
    @ # Compile feudc options test file

    @echo "Compile the options test file"
    clang -Wall -Wextra -Wpedantic -O2 test/test_option.c build/libfeudc.a -o build/test_option
    
build-test-option-flag: build-lib
    @ # Compile feudc options test file

    @echo "Compile the options test file"
    clang -Wall -Wextra -Wpedantic -O2 test/test_option_flag.c build/libfeudc.a -o build/test_option_flag
    
test: build-test-flag build-test-option build-test-option-flag
    @ # Test feudc with flags

    @echo
    @echo "Testing feudc with flags"
    ./build/test_flag -h
    ./build/test_flag --hello
    @echo

    ./build/test_flag -g
    ./build/test_flag --good-day
    
    @echo
    @echo "Testing feudc with options and flags"
    ./build/test_option_flag read -s
    ./build/test_option_flag read --story
    @echo
    
    ./build/test_option_flag -r --story
    ./build/test_option_flag --read --story
    
    @echo
    @echo "Testing feudc with options"
    ./build/test_option present
    ./build/test_option read storyboard
    @echo
    
    # ./build/test_flag hello --user
    # ./build/test_flag hello --user
