.POSIX: # POSIX Makefile, use make,gmake,pdpmake,bmake
.SUFFIXES:
.PHONY: all clean install check

PROJECT    =c-ipipe
VERSION    =1.0.0
CC         =$(TARGET_PREFIX)cc
CFLAGS     =-Wall -g3 -std=c99
PREFIX     =/usr/local
TOOLCHAINS =
EXE        =$(HOMEDRIVE:C:=.exe)
DESTDIR    =$(HOMEDRIVE)
PROGS      =ipipe$(EXE)

all: ipipe$(EXE)
clean:
	rm -f $(PROGS)
install:
	install -d $(DESTDIR)$(PREFIX)/bin
	install -m755 $(PROGS) $(DESTDIR)$(PREFIX)/bin
check:

ipipe$(EXE): ipipe.c
	$(CC) -o $@ ipipe.c $(CFLAGS) $(CPPFLAGS) $(LDFLAGS) $(LIBS)
