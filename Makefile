CC = $(CROSS)gcc
CFLAGS = -Wall -Os -ansi -pedantic

CFLAGS += -I/usr/include/libevdev-1.0/
LDLIBS += -levdev

all: main

clean:
	$(RM) main
