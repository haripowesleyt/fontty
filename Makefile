CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c23 -O2
PREFIX ?= /usr/local
INSTALL_DIR = $(PREFIX)/bin/
EXECUTABLE = fontty

all:
	$(CC) $(CFLAGS) -o $(EXECUTABLE) src/*.c

install: all
	@install -d $(INSTALL_DIR)
	install -m 755 $(EXECUTABLE) $(INSTALL_DIR)
	@rm $(EXECUTABLE)

uninstall:
	rm -rf $(INSTALL_DIR)/$(EXECUTABLE)

.PHONY: all install uninstall
