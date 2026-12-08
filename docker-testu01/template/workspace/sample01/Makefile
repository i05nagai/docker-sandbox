# Makefile for the sample01 comprehensive generator test.
#
# It links against the TestU01 libraries installed under the local ./usr
# prefix (two directories up from here: usr/lib and usr/include), matching
# the layout produced by docker_run_install.sh (./configure --prefix=./usr).
#
# Override PREFIX on the command line to use a different install location,
# e.g.:   make PREFIX=/usr/local

PREFIX ?= $(abspath ../)

CC      ?= gcc
CFLAGS  ?= -O2 -Wall
INCDIR   = $(PREFIX)/include
LIBDIR   = $(PREFIX)/lib

CPPFLAGS = -I$(INCDIR)
LDFLAGS  = -L$(LIBDIR)
LDLIBS   = -ltestu01 -lprobdist -lmylib -lm

TARGET   = sample01
SRC      = sample01.c

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ $(SRC) $(LDFLAGS) $(LDLIBS)

# Convenience target: run SmallCrush over the whole table.
# Ensures the shared libraries can be found at run time.
run: $(TARGET)
	LD_LIBRARY_PATH=$(LIBDIR) DYLD_LIBRARY_PATH=$(LIBDIR) ./$(TARGET)

clean:
	rm -f $(TARGET)
