alias test := test-all
alias clean := clean-up

build:
    echo "Building feudc"
    mkdir -p build/
    clang -shared -fPIC -o build/libfeudc.a src/feudc.c src/compare.c src/find.c

build-tests:
    clang -O2 -Wall test/checking_flags.c build/libfeudc.a -o build/checking_flags
    clang -O2 -Wall test/checking_options.c build/libfeudc.a -o build/checking_options
    clang -O2 -Wall test/checking_options_and_flags.c build/libfeudc.a -o build/checking_options_and_flags
    clang -O2 -Wall test/checking_for_values.c build/libfeudc.a -o build/checking_for_values

test-flag:
    ./build/checking_flags --hello
    ./build/checking_flags --bye

test-option:
    ./build/checking_options hello
    ./build/checking_options bye

test-oflag:
    ./build/checking_options_and_flags hello --now
    ./build/checking_options_and_flags bye --now

test-voption:
    ./build/checking_for_values hello "cpkg-team"
    ./build/checking_for_values bye = "cpkg-team"

test-all: build-tests test-flag test-option test-oflag test-voption

install: build
    echo "Installing feudc"
    sudo cp include/feudc.h /usr/include/feudc.h
    sudo install -m 0644 build/libfeudc.a /usr/lib/

remove:
    echo "Uninstalling feudc"
    sudo rm /usr/include/feudc.h
    sudo rm /usr/lib/libfeudc.a
    

clean-up:
    rm -r build/
