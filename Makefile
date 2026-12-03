detect_tool = $(firstword $(foreach tool,$(1),$(if $(shell command -v $(tool) 2>/dev/null),$(tool))))

ifeq ($(origin CC),default)
  CC := $(call detect_tool,clang gcc cc)
  ifeq ($(CC),)
    $(error No C compiler found. Install clang or gcc, or set CC=...)
  endif
endif


AR       := ar
CFLAGS   ?= -O2 -Wall -fPIC

SRC      := src
BUILD    := build
SOURCES  := $(SRC)/feudc.c $(SRC)/compare.c $(SRC)/find.c $(SRC)/flags.c $(SRC)/options.c
OBJECTS  := $(patsubst $(SRC)/%.c,$(BUILD)/%.o,$(SOURCES))

TARGET   := libfeudc.a
STATIC_LIB := $(BUILD)/$(TARGET)
HEADER   := include/feudc.h

PREFIX      ?= /usr/local
EXEC_PREFIX ?= $(PREFIX)
LIB_DIR     ?= $(EXEC_PREFIX)/lib
INCLUDE_DIR ?= $(PREFIX)/include
DATAROOTDIR ?= $(PREFIX)/share
LICENSE_DIR ?= $(DATAROOTDIR)/licenses/feudc

INSTALL      := install
INSTALL_DATA := $(INSTALL) -m 644

MAN3_DIR ?= $(PREFIX)/share/man/man3
MANPAGE  := man/feudc.3

.PHONY: all build install remove clean man

all: build

man:
	pandoc -s -t man man/feudc.3.md -o $(MANPAGE)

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
	$(INSTALL) -d $(DESTDIR)$(MAN3_DIR)
	$(INSTALL_DATA) $(MANPAGE) $(DESTDIR)$(MAN3_DIR)/feudc.3


remove:
	rm -f $(DESTDIR)$(LIB_DIR)/$(TARGET)
	rm -f $(DESTDIR)$(INCLUDE_DIR)/feudc.h
	rm -rf $(DESTDIR)$(LICENSE_DIR)
	rm -f $(DESTDIR)$(MAN3_DIR)/feudc.3


clean:
	rm -rf $(BUILD)
