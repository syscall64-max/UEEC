SHELL := /bin/sh
.DEFAULT_GOAL := all
CC = gcc
CORE := ../../../../Core/Headers
ARCHS := arm32 arm64 loongarch64 powerpc32 powerpc64 riscv32 riscv64 sparc32 sparc64 x86 x86-64 s390x
SOURCES := $(sort $(wildcard Tests/test_*.c))
STRICT := -std=c11 -Wall -Wextra -Wpedantic -Werror -UNDEBUG

.PHONY: all test sanitize clean help $(ARCHS)
all: test sanitize

test:
	@set -eu; test -n "$(SOURCES)"; \
	d=$$(mktemp -d "$(CURDIR)/.ueec-test.XXXXXXXX"); \
	trap 'rm -rf -- "$$d"' EXIT; trap 'exit 130' INT; trap 'exit 143' TERM; trap 'exit 129' HUP; \
	for src in $(SOURCES); do \
	    name=$$(basename "$$src" .c); \
	    $(CC) $(CPPFLAGS) $(CFLAGS) $(STRICT) -O2 -I"$(CORE)" "$$src" -o "$$d/$$name" $(LDFLAGS); \
	    "$$d/$$name"; printf 'PASS: %s\n' "$$name"; \
	done

sanitize:
	@set -eu; test -n "$(SOURCES)"; \
	d=$$(mktemp -d "$(CURDIR)/.ueec-test.XXXXXXXX"); \
	trap 'rm -rf -- "$$d"' EXIT; trap 'exit 130' INT; trap 'exit 143' TERM; trap 'exit 129' HUP; \
	for src in $(SOURCES); do \
	    name=$$(basename "$$src" .c); \
	    $(CC) $(CPPFLAGS) $(CFLAGS) $(STRICT) -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -I"$(CORE)" "$$src" -o "$$d/$$name" $(LDFLAGS); \
	    ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1 "$$d/$$name"; \
	    printf 'PASS: %s (ASan/UBSan)\n' "$$name"; \
	done

x86-64:
	@test "$$(uname -m)" = x86_64 || { echo "x86-64 native host required" >&2; exit 1; }
	@$(MAKE) --no-print-directory all

$(filter-out x86-64,$(ARCHS)):
	@printf 'NOT IMPLEMENTED: %s native/cross execution target\n' "$@" >&2; exit 1

clean:
	@find . -maxdepth 1 -type d -name '.ueec-test.????????' -exec rm -rf -- {} +
	@echo "Temporary test directories removed."

help:
	@printf '%s\n' 'make all       host metadata tests + sanitizers' 'make x86-64    same tests on native x86-64' 'make test      strict host tests' 'make sanitize  host ASan/UBSan tests' 'make clean     remove abandoned test directories (when no tests are running)' 'Other architecture targets are reserved, not yet implemented.'
