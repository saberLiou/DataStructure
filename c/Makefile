# Makefile for the C implementations, following the Makefile conventions of
# the GNU Coding Standards (standard targets and variables).
#
# Usage (from the project root):
#   make -C c                          Build every program into build/c/.
#   make -C c basic_concepts/sum       Build one program.
#   make -C c run P=basic_concepts/sum Build one program and run it.
#   make -C c clean                    Remove the build output.
#   make -C c format                   Format sources with clang-format.
#   make -C c format-check             Fail if any source is not formatted.
#
# Override any variable on the command line, e.g.
#   make -C c CC=clang CFLAGS='-O0 -g'

SHELL = /bin/sh

.SUFFIXES:
.SUFFIXES: .c .o

# ---------------------------------------------------------------------------
# Directories
# ---------------------------------------------------------------------------

# Source directory: the directory containing this Makefile.
srcdir := $(patsubst %/,%,$(dir $(abspath $(lastword $(MAKEFILE_LIST)))))
# Build directory: compiled files never go into the source directory.
builddir = $(abspath $(srcdir)/../build/c)

# Installation directories.
prefix = /usr/local
exec_prefix = $(prefix)
bindir = $(exec_prefix)/bin

# ---------------------------------------------------------------------------
# Programs and flags
# ---------------------------------------------------------------------------

CC = gcc
INSTALL = install
INSTALL_PROGRAM = $(INSTALL)
# Falls back to the copy bundled with the Xcode Command Line Tools on macOS.
CLANG_FORMAT = $(shell command -v clang-format 2>/dev/null || xcrun --find clang-format 2>/dev/null || echo clang-format)

# User-overridable flags.
CFLAGS = -g -O2
CPPFLAGS =
LDFLAGS =
LIBS =

# Flags required to build this project; kept apart from CFLAGS/CPPFLAGS so
# that overriding those does not break the build or silence the warnings.
ALL_CPPFLAGS = -I$(srcdir)/include $(CPPFLAGS)
ALL_CFLAGS = -std=gnu17 -Wall -Wextra -MMD -MP $(CFLAGS)

# ---------------------------------------------------------------------------
# Sources
# ---------------------------------------------------------------------------

# Shared implementations in lib/, linked into every program.
LIB_SRCS := $(wildcard $(srcdir)/lib/*.c)
LIB_OBJS := $(patsubst $(srcdir)/%.c,$(builddir)/%.o,$(LIB_SRCS))

# Every other .c file in a sub-directory is a program with its own main().
PROG_SRCS := $(filter-out $(LIB_SRCS),$(wildcard $(srcdir)/*/*.c))
PROGRAMS := $(patsubst $(srcdir)/%.c,%,$(PROG_SRCS))
PROG_BINS := $(addprefix $(builddir)/,$(PROGRAMS))

FORMAT_SRCS := $(LIB_SRCS) $(PROG_SRCS) $(wildcard $(srcdir)/include/*.h)

# ---------------------------------------------------------------------------
# Standard targets
# ---------------------------------------------------------------------------

.PHONY: all install installdirs uninstall clean distclean mostlyclean \
	run format format-check $(PROGRAMS)

all: $(PROG_BINS)

# Short names, e.g. "make basic_concepts/sum".
$(PROGRAMS): %: $(builddir)/%

$(PROG_BINS): $(builddir)/%: $(builddir)/%.o $(LIB_OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LIBS)

$(builddir)/%.o: $(srcdir)/%.c
	@mkdir -p $(dir $@)
	$(CC) -c $(ALL_CPPFLAGS) $(ALL_CFLAGS) $< -o $@

# Keep object files after linking.
.SECONDARY:

install: all installdirs
	for p in $(PROG_BINS); do \
		$(INSTALL_PROGRAM) $$p $(DESTDIR)$(bindir)/`basename $$p`; \
	done

installdirs:
	mkdir -p $(DESTDIR)$(bindir)

uninstall:
	for p in $(PROGRAMS); do \
		rm -f $(DESTDIR)$(bindir)/`basename $$p`; \
	done

mostlyclean: clean

clean:
	rm -rf $(builddir)

distclean: clean

# ---------------------------------------------------------------------------
# Convenience targets
# ---------------------------------------------------------------------------

run:
	@if [ -z "$(P)" ]; then \
		echo "Usage: make run P=<program>, e.g. P=basic_concepts/sum"; \
		echo "Programs: $(PROGRAMS)"; \
		exit 1; \
	fi
	@$(MAKE) -s --no-print-directory -f $(srcdir)/Makefile $(builddir)/$(P)
	@$(builddir)/$(P)

format:
	$(CLANG_FORMAT) -i $(FORMAT_SRCS)

format-check:
	$(CLANG_FORMAT) --dry-run --Werror $(FORMAT_SRCS)

-include $(LIB_OBJS:.o=.d) $(PROG_BINS:=.d)
