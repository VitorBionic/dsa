.PHONY: all test debug clean install uninstall
.SECONDARY:

CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -fPIC -MMD -MP
CPPFLAGS = -Iinclude

AR = ar
ARFLAGS = rcs

LDFLAGS =
LDLIBS =

RM = rm -rf

BUILDDIR = build/release

PREFIX ?= /usr/local

ifeq ($(filter debug test,$(MAKECMDGOALS)),)
CFLAGS += -O2
else
BUILDDIR = build/debug
CFLAGS += -Werror \
          -g \
          -O0 \
          -fsanitize=address,undefined \
          -fno-omit-frame-pointer
endif

OBJDIR = $(BUILDDIR)/obj
LIBDIR = $(BUILDDIR)/lib
BINDIR = $(BUILDDIR)/bin

TESTDIR = $(BINDIR)/tests
OBJTESTDIR = $(OBJDIR)/tests

SOURCES := $(shell find src -name '*.c')

OBJECTS := $(patsubst src/%.c,$(OBJDIR)/%.o,$(SOURCES))

DEPS := $(OBJECTS:.o=.d)

TESTSOURCES := $(shell find tests -name '*.c')

TESTOBJECTS := $(patsubst tests/%.c,$(OBJTESTDIR)/%.o,$(TESTSOURCES))

TESTS := $(patsubst tests/%.c,$(TESTDIR)/%,$(TESTSOURCES))

TESTDEPS := $(TESTOBJECTS:.o=.d)

all: $(LIBDIR)/libdsa.so $(LIBDIR)/libdsa.a

$(LIBDIR)/libdsa.so: $(OBJECTS) | $(LIBDIR)
	$(LINK.c) -shared $^ $(LDLIBS) -o $@

$(LIBDIR)/libdsa.a: $(OBJECTS) | $(LIBDIR)
	$(AR) $(ARFLAGS) $@ $?

$(OBJDIR)/%.o: src/%.c | $(OBJDIR)
	@mkdir -p $(dir $@)
	$(COMPILE.c) $(OUTPUT_OPTION) $<

$(OBJDIR):
	@mkdir -p $@

$(LIBDIR):
	@mkdir -p $@

$(BINDIR):
	@mkdir -p $@

$(TESTDIR):
	@mkdir -p $@

$(OBJTESTDIR):
	@mkdir -p $@

debug: all

test: $(TESTS)
	@for t in $(TESTS); do \
		$$t; \
	done

$(TESTDIR)/%: $(OBJTESTDIR)/%.o $(OBJECTS) | $(TESTDIR)
	@mkdir -p $(dir $@)
	$(LINK.c) $^ $(LDLIBS) -o $@

$(OBJTESTDIR)/%.o: tests/%.c | $(OBJTESTDIR)
	@mkdir -p $(dir $@)
	$(COMPILE.c) $(OUTPUT_OPTION) $<

clean:
	$(RM) build dsa.pc

dsa.pc: dsa.pc.in
	sed 's|@PREFIX@|$(PREFIX)|g' $< > $@

install: all dsa.pc
	install -d $(PREFIX)/include/dsa
	install -d $(PREFIX)/lib
	install -d $(PREFIX)/lib/pkgconfig
	cp -r include/* $(PREFIX)/include/dsa/
	install -m 644 $(LIBDIR)/libdsa.a $(PREFIX)/lib/
	install -m 755 $(LIBDIR)/libdsa.so $(PREFIX)/lib/
	install -m 644 dsa.pc $(PREFIX)/lib/pkgconfig/

uninstall:
	rm -rf $(PREFIX)/include/dsa
	rm -f $(PREFIX)/lib/libdsa.so
	rm -f $(PREFIX)/lib/libdsa.a
	rm -f $(PREFIX)/lib/pkgconfig/dsa.pc

-include $(DEPS) $(TESTDEPS)
