#!/bin/sh
export PLAN9=$HOME/git PATH=$HOME/.local/nvbin:$HOME/.local/bin:$PATH:$HOME/git/bin
command -v nvapps >/dev/null && nvapps
[ -f $HOME/.Xresources ] && xrdb -merge $HOME/.Xresources
screens
if [ "$(hostname)" = freeBASED ]; then setxkbmap -layout us,fr -option grp:alt_shift_toggle; else setxkbmap us; fi
xsetroot -cursor_name left_ptr
wall restore &
f=${XDG_RUNTIME_DIR:-/tmp}/dwm-logout
rm -f "$f"
while :; do
	t=$(date +%s)
	dwm 2>>/tmp/dwm.$USER.log
	[ -e "$f" ] && break
	[ $(( $(date +%s) - t )) -lt 3 ] && break
done
rm -f "$f"
