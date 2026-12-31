# st version
VERSION = 0.9.3

# Customize below to fit your system

# paths
PREFIX = /usr/local
MANPREFIX = $(PREFIX)/share/man

PKG_CONFIG = pkg-config
XLIBS = x11 xft fontconfig freetype2

# includes and libs, setup.sh empties UTIL on illumos
UTIL = -lutil
INCS = `$(PKG_CONFIG) --cflags $(XLIBS)`
LIBS = -lm -lrt $(UTIL) `$(PKG_CONFIG) --libs $(XLIBS)`

# flags
STCPPFLAGS = -DVERSION=\"$(VERSION)\" -D_XOPEN_SOURCE=600 -D__EXTENSIONS__
STCFLAGS = $(INCS) $(STCPPFLAGS) $(CPPFLAGS) $(CFLAGS)
STLDFLAGS = $(LIBS) $(LDFLAGS)

# compiler and linker
# CC = c99
