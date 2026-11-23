alias test := test-all
alias clean := clean-up

build:
    mkdir -p build/
    clang -shared -fPIC -o build/feudc.a src/feudc.c src/compare.c

    clang -O2 -Wall test/checking_flags.c build/feudc.a -o build/checking_flags
    clang -O2 -Wall test/checking_options.c build/feudc.a -o build/checking_options
    clang -O2 -Wall test/checking_options_and_flags.c build/feudc.a -o build/checking_options_and_flags
    clang -O2 -Wall test/checking_for_values.c build/feudc.a -o build/checking_for_values

test-flag:
    # ./build/checking -h
    ./build/checking_flags --hello
    ./build/checking_flags --bye

test-option:
    ./build/checking_options hello
    ./build/checking_options bye

test-oflag:
    ./build/checking_options_and_flags hello --now
    ./build/checking_options_and_flags bye --now

test-voption:
    ./build/checking_for_values hello="cpkg-team"
    ./build/checking_for_values hello "cpkg-team"
     
    ./build/checking_for_values bye="cpkg-team"
    ./build/checking_for_values bye "cpkg-team"

test-all: test-flag test-option test-oflag test-voption

clean-up:
    rm -r build/
