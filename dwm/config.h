/* See LICENSE file for copyright and license details. */
/* torter's dwm: stock look, new windows on the screen the mouse is on, a few patches (swallow, movestack, gaps, attachaside, fullscreen) */

#include <X11/XF86keysym.h>

/* appearance */
static const unsigned int borderpx  = 4;        /* border pixel of windows */
static const unsigned int gappx     = 8;        /* gap between tiled windows, none when one is alone */
static const unsigned int snap      = 16;       /* snap pixel */
static const int showbar            = 0;        /* 0 means no bar */
static const int topbar             = 1;        /* 0 means bottom bar */
static const int barpad             = 8;        /* extra bar height, half above the text and half below */
/* comic sans, the tag icons from comic shanns nerd font */
static const char *fonts[]          = { "Comic Sans MS:size=11", "ComicShannsMono Nerd Font:size=11" };
static const char dmenufont[]       = "Comic Sans MS:size=11";

/* gruvbox dark: a warm dark bar, gruvbox yellow for whatever has focus */
static const char col_bg[]          = "#282828";   /* bar */
static const char col_fg[]          = "#ebdbb2";   /* text */
static const char col_dim[]         = "#504945";   /* borders of windows you're not in */
static const char col_selfg[]       = "#282828";   /* text on the yellow */
static const char col_sel[]         = "#d79921";   /* focus */
/* two-tone window borders, thin: near-black outside, gruvbox grey inside, yellow when focused */
static const int inbordw            = 2;
static const char *bordcols[]       = { "#1d2021", "#504945", "#d79921" };	/* outer, inner, inner focused */
static const char *colors[][3]      = {
	/*               fg         bg       border   */
	[SchemeNorm] = { col_fg,    col_bg,  col_dim },
	[SchemeSel]  = { col_selfg, col_sel, col_sel },
};

/* tagging: a number and what usually lives there. terminal, web, code, files, chat, music, games, video, other */
static const char *tags[] = {
	"1 ", "2 ", "3 ", "4 ", "5 ",
	"6 ", "7 ", "8 ", "9 ",
};

static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
	/* class  instance  title                 tags mask  isfloating  monitor  (only dialogs and fixed-size windows float) */
	/* picture-in-picture video stays on every desktop */
	{ NULL,   NULL,     "Picture-in-Picture", ~0,        1,          -1 },
};

/* swallowing: windows opened from these terminals take the terminal's place until they close */
static const char *terminals[] = { "st-256color", "St", "kitty" };
/* and these never swallow their terminal: things you want to see next to it */
static const char *noswallow[] = { "Xephyr", "xev" };

/* layout(s) */
static const float mfact     = 0.55; /* factor of master area size [0.05..0.95] */
static const int nmaster     = 1;    /* number of clients in master area */
static const int resizehints = 0;    /* 0: terminals fill their tile, no gaps around st */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
static const int refreshrate = 120;  /* refresh rate (per second) for client move/resize */

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "><>",      NULL },    /* first entry is default: floating, like bosozoku */
	{ "[]=",      tile },
	{ "[M]",      monocle },
};

/* key definitions */
#define MODKEY Mod4Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static char dmenumon[8]; /* component of dmenucmd, manipulated in spawn() */
static const char *dmenucmd[] = { "dmenu_run", "-i", "-m", dmenumon, "-fn", dmenufont, "-nb", col_bg, "-nf", col_fg, "-sb", col_sel, "-sf", col_selfg, "-p", "run:", NULL };
static const char *termcmd[]  = { "st", NULL };
/* screenshots: shot saves to ~/Pictures/screenshots and copies it too */
static const char *shotfull[] = { "shot", NULL };
static const char *shotarea[] = { "shot", "area", NULL };

/* vol and light know which system they are on */
static const char *micmute[] = { "vol", "micmute", NULL };
/* after a volume key, poke dwmstat so the bar shows the new number now, not in 20 seconds */
#define VOL(cmd) SHCMD(cmd "; pkill -USR1 -x dwmstat")

/* wallpapers: wall picks from ~/Pictures/wallpapers */
static const char *wallmenu[] = { "wall", NULL };
static const char *wallnext[] = { "wall", "next", NULL };
static const char *wallprev[] = { "wall", "prev", NULL };

static const Key keys[] = {
	/* modifier                     key        function        argument */
	{ MODKEY,                       XK_d,      spawn,          {.v = dmenucmd } },
	{ MODKEY,                       XK_t,      spawn,          {.v = termcmd } },
	{ MODKEY,                       XK_a,      spawn,          SHCMD("tui") },
	{ MODKEY|ShiftMask,             XK_Return, spawn,          {.v = termcmd } },
	{ MODKEY,                       XK_b,      togglebar,      {0} },
	{ MODKEY,                       XK_j,      focusstack,     {.i = +1 } },
	{ MODKEY,                       XK_k,      focusstack,     {.i = -1 } },
	/* shift moves the window itself down or up the stack */
	{ MODKEY|ShiftMask,             XK_j,      movestack,      {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_k,      movestack,      {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_Down,   movestack,      {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_Up,     movestack,      {.i = -1 } },
	/* i adds a window to the master side, o takes one off (it was on d, which also opened dmenu) */
	{ MODKEY,                       XK_i,      incnmaster,     {.i = +1 } },
	{ MODKEY,                       XK_o,      incnmaster,     {.i = -1 } },
	{ MODKEY,                       XK_h,      setmfact,       {.f = -0.05} },
	{ MODKEY,                       XK_l,      setmfact,       {.f = +0.05} },
	{ MODKEY|ShiftMask,             XK_h,      setmfact,       {.f = 1.55} },   /* back to the starting split */
	{ MODKEY,                       XK_Return, zoom,           {0} },
	{ MODKEY,                       XK_Tab,    view,           {0} },
	{ MODKEY,                       XK_q,      killclient,     {0} },
	/* layouts: r tiled, m monocle. f makes a window fullscreen and back.
	 * only dialogs and fixed-size windows float */
	{ MODKEY,                       XK_r,      setlayout,      {.v = &layouts[1]} },
	{ MODKEY,                       XK_m,      setlayout,      {.v = &layouts[2]} },
	{ MODKEY,                       XK_space,  setlayout,      {.v = &layouts[0]} },
	/* gaming mode: picom off and the screen never blanks, g again to go back (~/.local/bin/play) */
	{ MODKEY,                       XK_g,      spawn,          SHCMD("play") },
	{ MODKEY,                       XK_f,      togglefullscreen, {0} },
	/* the arrows do what j and k do */
	{ MODKEY,                       XK_Down,   focusstack,     {.i = +1 } },
	{ MODKEY,                       XK_Up,     focusstack,     {.i = -1 } },
	{ MODKEY,                       XK_Right,  focusstack,     {.i = +1 } },
	{ MODKEY,                       XK_Left,   focusstack,     {.i = -1 } },
	{ MODKEY,                       XK_0,      view,           {.ui = ~0 } },
	{ MODKEY|ShiftMask,             XK_0,      tag,            {.ui = ~0 } },
	{ MODKEY,                       XK_comma,  focusmon,       {.i = -1 } },
	{ MODKEY,                       XK_period, focusmon,       {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_comma,  tagmon,         {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_period, tagmon,         {.i = +1 } },
	/* the sound keys on the keyboard */
	{ 0,                            XF86XK_AudioRaiseVolume, spawn, VOL("vol up") },
	{ 0,                            XF86XK_AudioLowerVolume, spawn, VOL("vol down") },
	{ 0,                            XF86XK_AudioMute,        spawn, VOL("vol mute") },
	{ 0,                            XF86XK_AudioMicMute,     spawn, {.v = micmute } },
	/* screen brightness, never all the way to black */
	{ 0,                            XF86XK_MonBrightnessUp,   spawn, VOL("light up") },
	{ 0,                            XF86XK_MonBrightnessDown, spawn, VOL("light down") },
	/* print screen: the whole screen. shift+print: drag a box */
	{ 0,                            XK_Print,  spawn,          {.v = shotfull } },
	{ ShiftMask,                    XK_Print,  spawn,          {.v = shotarea } },
	{ MODKEY|ShiftMask,             XK_s,      spawn,          {.v = shotarea } },
	/* gaps: super+- smaller, super+= bigger, super+shift+= none */
	{ MODKEY,                       XK_minus,  setgaps,        {.i = -2 } },
	{ MODKEY,                       XK_equal,  setgaps,        {.i = +2 } },
	{ MODKEY|ShiftMask,             XK_equal,  setgaps,        {.i = 0 } },
	/* wallpaper: super+w a menu, super+shift+w the next one, super+ctrl+w the one before */
	{ MODKEY,                       XK_w,      spawn,          {.v = wallmenu } },
	{ MODKEY|ShiftMask,             XK_w,      spawn,          {.v = wallnext } },
	{ MODKEY|ControlMask,           XK_w,      spawn,          {.v = wallprev } },
	TAGKEYS(                        XK_1,                      0)
	TAGKEYS(                        XK_2,                      1)
	TAGKEYS(                        XK_3,                      2)
	TAGKEYS(                        XK_4,                      3)
	TAGKEYS(                        XK_5,                      4)
	TAGKEYS(                        XK_6,                      5)
	TAGKEYS(                        XK_7,                      6)
	TAGKEYS(                        XK_8,                      7)
	TAGKEYS(                        XK_9,                      8)
	/* shift+q restarts dwm (.xinitrc starts it again, windows stay open), ctrl+shift+q logs out */
	{ MODKEY|ShiftMask,             XK_q,      quit,           {0} },
	{ MODKEY|ControlMask|ShiftMask, XK_q,      spawn,          SHCMD("touch \"${XDG_RUNTIME_DIR:-/tmp}/dwm-logout\"; kill $PPID") },
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },
	{ ClkStatusText,        0,              Button2,        spawn,          {.v = termcmd } },
	/* super+click puts a window in the master spot, no dragging: dragging would make it float */
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};
