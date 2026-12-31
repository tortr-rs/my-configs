# dmenu version
VERSION = 5.4

# paths
PREFIX = /usr/local
MANPREFIX = $(PREFIX)/share/man

PKG_CONFIG = pkg-config
XLIBS = x11 xinerama fontconfig xft

# includes and libs
INCS = `$(PKG_CONFIG) --cflags $(XLIBS)`
LIBS = `$(PKG_CONFIG) --libs $(XLIBS)`

# flags
CPPFLAGS = -D_DEFAULT_SOURCE -D_BSD_SOURCE -D__EXTENSIONS__ -D__BSD_VISIBLE=1 -D_XOPEN_SOURCE=700 -DVERSION=\"$(VERSION)\" -DXINERAMA
CFLAGS   = -std=c99 -pedantic -Wall -Os $(INCS) $(CPPFLAGS)
LDFLAGS  = $(LIBS)

# compiler and linker
CC = cc
