CC ?= cc
CFLAGS ?= -Os -Wall -Wextra -Werror -std=c99
PREFIX ?= /usr/local
all: x0tctl x0t-probe
x0tctl: src/ctl.c
	$(CC) $(CFLAGS) $< -o $@
test: all
	$(CC) $(CFLAGS) -Isrc src/core.c tests/test.c -o test-core
	./test-core
	./x0tctl refresh 165 | grep 6.060606
	! ./x0tctl refresh nan
install: x0tctl x0t-probe
	install -Dm755 x0tctl $(DESTDIR)$(PREFIX)/bin/x0tctl
clean:
	rm -f x0tctl test-core x0t-probe
.PHONY: all test install clean

x0t-probe: src/probe.c
	$(CC) $(CFLAGS) $< -o $@

all: x0t-universal
x0t-universal: src/universal.c
	$(CC) $(CFLAGS) $< -o $@
.PHONY: test-universal
test-universal: x0t-universal
	./x0t-universal --self-test
