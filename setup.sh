#!/bin/sh
# setup.sh: build dwm and st, install them and their scripts under ~/.local, and ~/.xinitrc
# PREFIX=/somewhere to put them elsewhere
set -e
cd "$(dirname "$0")"
PREFIX=${PREFIX:-$HOME/.local}
export PREFIX

b() { make "PREFIX=$PREFIX" "$@"; }

if [ "$(uname)" = SunOS ]; then
	PKG_CONFIG_PATH=/usr/lib/amd64/pkgconfig
	export PKG_CONFIG_PATH
	b() { make "PREFIX=$PREFIX" "CC=gcc -m64" UTIL= "$@"; }
fi

for d in dwm st; do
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
