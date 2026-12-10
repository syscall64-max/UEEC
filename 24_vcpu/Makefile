CC ?= gcc
CFLAGS ?= -O2 -Wall -Wextra -Werror -std=c11
LDFLAGS ?= -static
RUNNER ?=
all: build/vcpu
build/vcpu: vcpu.c ../დოკუმენტები/ueec.h
	mkdir -p build
	$(CC) $(CFLAGS) vcpu.c $(LDFLAGS) -o $@
test: all
	python3 test.py $(RUNNER)
clean:
	rm -rf build
.PHONY: all test clean
