CC       := clang
AR       := ar
CFLAGS   := -O2 -Wall -fPIC

SRC      := src
BUILD    := build
SOURCES  := $(SRC)/feudc.c $(SRC)/compare.c $(SRC)/find.c
OBJECTS  := $(patsubst $(SRC)/%.c,$(BUILD)/%.o,$(SOURCES))

TARGET   := libfeudc.a
STATIC_LIB := $(BUILD)/$(TARGET)
HEADER   := include/feudc.h

PREFIX      ?= /usr
EXEC_PREFIX ?= $(PREFIX)
LIB_DIR     ?= $(EXEC_PREFIX)/lib
INCLUDE_DIR ?= $(PREFIX)/include
DATAROOTDIR ?= $(PREFIX)/share
LICENSE_DIR ?= $(DATAROOTDIR)/licenses/feudc

INSTALL      := install
INSTALL_DATA := $(INSTALL) -m 644

.PHONY: all build install remove clean

all: build

build: $(STATIC_LIB)

$(BUILD)/%.o: $(SRC)/%.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(STATIC_LIB): $(OBJECTS)
	$(AR) rcs $@ $^

install: build
	$(INSTALL) -d $(DESTDIR)$(LIB_DIR)
	$(INSTALL) -d $(DESTDIR)$(INCLUDE_DIR)
	$(INSTALL) -d $(DESTDIR)$(LICENSE_DIR)
	$(INSTALL_DATA) $(STATIC_LIB) $(DESTDIR)$(LIB_DIR)/$(TARGET)
	$(INSTALL_DATA) $(HEADER) $(DESTDIR)$(INCLUDE_DIR)/feudc.h
	$(INSTALL_DATA) LICENSE $(DESTDIR)$(LICENSE_DIR)/LICENSE

remove:
	rm -f $(DESTDIR)$(LIB_DIR)/$(TARGET)
	rm -f $(DESTDIR)$(INCLUDE_DIR)/feudc.h
	rm -rf $(DESTDIR)$(LICENSE_DIR)

clean:
	rm -rf $(BUILD)
