#!/bin/sh
# setup.sh: build dwm, st and dmenu, install them and their scripts under ~/.local, and ~/.xinitrc
# PREFIX=/somewhere to put them elsewhere
set -e
cd "$(dirname "$0")"
PREFIX=${PREFIX:-$HOME/.local}
export PREFIX

b() { make "PREFIX=$PREFIX" "$@"; }

if [ "$(uname)" = SunOS ]; then
	r=0
	pfexec pkg install --accept \
		developer/gcc-14 developer/build/gnu-make system/header x11/header/x11-protocols \
		x11/library/libx11 x11/library/libxcb x11/library/libxft x11/library/libxinerama \
		system/library/fontconfig system/library/freetype-2 \
		x11/session/xinit x11/xrdb x11/xsetroot x11/keyboard/setxkbmap x11/xrandr x11/diagnostic/xdpyinfo \
		image/imagemagick x11/xclip x11/xbacklight \
		system/font/terminus system/font/truetype/symbols-nerd \
		terminal/tmux web/browser/w3m network/rtorrent || r=$?
	# 4 is nothing to do
	[ $r = 0 ] || [ $r = 4 ] || exit $r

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

# start dwm at login on the console. no exec, so a broken X still leaves a shell
if [ "$(uname)" = SunOS ] && ! grep '# start dwm' "$HOME/.profile" >/dev/null 2>&1; then
	cat >> "$HOME/.profile" <<'EOF'

# start dwm
case $(tty) in
/dev/console|/dev/vt/*) [ -z "$DISPLAY" ] && command -v startx >/dev/null && startx ;;
esac
EOF
fi
