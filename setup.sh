#!/bin/sh
# setup.sh: build dwm, st and dmenu, install them and their scripts under ~/.local, and ~/.xinitrc
# PREFIX=/somewhere to put them elsewhere
set -e
cd "$(dirname "$0")"
PREFIX=${PREFIX:-$HOME/.local}
export PREFIX

b() { make "PREFIX=$PREFIX" "$@"; }

if [ "$(uname)" = SunOS ]; then
	# no pkg-config there
	b() {
		gmake "PREFIX=$PREFIX" "CC=gcc -m64" INCS=-I/usr/include/freetype2 \
			"LIBS=-lX11 -lX11-xcb -lxcb -lxcb-res -lXinerama -lXft -lfontconfig -lfreetype -lm" "$@"
	}
fi

for d in dwm st dmenu; do
	(cd $d && b clean && b install)
done

mkdir -p "$PREFIX/bin"
for f in bin/*; do
	cp "$f" "$PREFIX/bin/"
done

if [ -f "$HOME/.xinitrc" ] && ! cmp -s xinitrc "$HOME/.xinitrc"; then
	[ -e "$HOME/.xinitrc.bak" ] && { echo "setup: ~/.xinitrc and ~/.xinitrc.bak both exist, left alone" >&2; exit 1; }
	mv "$HOME/.xinitrc" "$HOME/.xinitrc.bak"
fi
cp xinitrc "$HOME/.xinitrc"
