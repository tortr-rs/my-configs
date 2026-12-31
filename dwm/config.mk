# dwm version
VERSION = 6.6

# Customize below to fit your system

# paths
PREFIX = /usr/local
MANPREFIX = ${PREFIX}/share/man

PKG_CONFIG = pkg-config
XLIBS = x11 x11-xcb xcb xcb-res xinerama fontconfig xft

# includes and libs
INCS = `${PKG_CONFIG} --cflags ${XLIBS}`
LIBS = `${PKG_CONFIG} --libs ${XLIBS}`

# flags, __EXTENSIONS__ is illumos and __BSD_VISIBLE is FreeBSD for _DEFAULT_SOURCE
CPPFLAGS = -D_DEFAULT_SOURCE -D_BSD_SOURCE -D__EXTENSIONS__ -D__BSD_VISIBLE=1 -D_XOPEN_SOURCE=700L -DVERSION=\"${VERSION}\" -DXINERAMA
CFLAGS   = -std=c99 -pedantic -Wall -Wno-deprecated-declarations -Os ${INCS} ${CPPFLAGS}
LDFLAGS  = ${LIBS}

# compiler and linker
CC = cc
