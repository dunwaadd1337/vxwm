#pragma once

/* See LICENSE file for copyright and license details. */
#include <X11/XF86keysym.h> /* Библиотека для работы мультимедийных клавиш (звук, яркость и т.д.) */

/* appearance */
static const unsigned int borderpx  = 0;        /* border pixel of windows */
static const unsigned int snap      = 0;       /* snap pixel */
static const int showbar            = 1;        /* 0 means no bar */
static const int topbar             = 1;        /* 0 means bottom bar */
static const char *fonts[]          = { "monospace:size=10" };
static const char dmenufont[]       = "monospace:size=10";
#define COORDINATES_STYLE "[x%d y%d]"

static MAYBE_CONST char normbgcolor[]           = "#000000";
static MAYBE_CONST char normbordercolor[]       = "#000000";
static MAYBE_CONST char normfgcolor[]           = "#bbbbbb";
static MAYBE_CONST char selfgcolor[]            = "#eeeeee";
static MAYBE_CONST char selbordercolor[]        = "#000000";
static MAYBE_CONST char selbgcolor[]            = "#000000";
static MAYBE_CONST char *colors[][3] = {
       /*               fg           bg           border   */
       [SchemeNorm] = { normfgcolor, normbgcolor, normbordercolor },
       [SchemeSel]  = { selfgcolor,  selbgcolor,  selbordercolor  },
};

#define CASCADE_NEW_FLOATING_WINDOWS 1 
#define CASCADE_STEP 40 
#define CENTER_NEW_FLOATING_WINDOWS 0 
#define NEW_FLOATING_WINDOWS_APPEAR_UNDER_CURSOR 0 

#if GAPS
static const unsigned int gappx = 0;
#endif

#if BAR_HEIGHT
static const int user_bh = 0;
#endif

#if BAR_PADDING
static const int top_vertpad = 4;          
static const int bottom_vertpad = 0;       
static const int left_sidepad = 150;         
static const int right_sidepad = 150;        
#endif

#define BAR_ALWAYS_ON_TOP 1 

#if EXTERNAL_BARS
#define EXTERNAL_BARS_ALWAYS_ON_TOP 1 
#endif

#if INFINITE_TAGS
#define PINNED_WINDOWS_ALWAYS_ON_TOP 1 
#endif

/* tagging */
static const char *tags[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9" };

#if OCCUPIED_TAGS_DECORATION
static const char *occupiedtags[] = { "1+", "2+", "3+", "4+", "5+", "6+", "7+", "8+", "9+" };
#endif

#if INFINITE_TAGS
#define MOVE_CANVAS_STEP 120 
#endif

#if OVERVIEW
#define OVERVIEW_MAX_ZOOM 0.5 /* максимальное приближение overview (меньше = сильнее отъезд) */
#define OVERVIEW_MIN_ZOOM 0.1 /* минимальное приближение, дальше ближайшие окна не добавляются */
#define OVERVIEW_PADDING 32    /* отступ от краёв рабочей области в пикселях экрана */
#define OVERVIEW_NEAREST 5     /* сколько окон вокруг главного показывать (включая его) */
#endif

#if INFINITE_TAGS && IT_SHOW_COORDINATES_IN_BAR
#define COORDINATES_DIVISOR 10 
#endif

#if MOVE_RESIZE_WITH_KEYBOARD
#define MOVE_WITH_KEYBOARD_STEP 50 
#define RESIZE_WITH_KEYBOARD_STEP 50 
#define SCROLL_RESIZE_STEP 40
#endif

#if AUTOSTART
static const char *const autostart[] = {
    "picom", /* Композитор: прозрачность + blur */
    "pgrep -x plank >/dev/null || /home/dynua/.local/bin/plank",
    NULL 
};
#endif

static const Rule rules[] = {
    /* class      instance    title       tags mask     isfloating   monitor */
    { "Gimp",     NULL,       NULL,       0,            1,           -1 },
    { "Firefox",  NULL,       NULL,       1 << 8,       0,           -1 },
};

/* layout(s) */
static const float mfact     = 0.55; 
static const int nmaster     = 1;    
static const int resizehints = 1;    
static const int lockfullscreen = 1; 
#if LOCK_MOVE_RESIZE_REFRESH_RATE
static const int refreshrate = 360;  
#endif 
static const Layout layouts[] = {
    /* symbol     arrange function */
    { "><>",      NULL },    /* floating behavior */
    { "[]=",      tile },    /* default tile */
    { "[M]",      monocle }, /* fullscreen/maximize like mode */
};

/* key definitions */
#define MODKEY Mod4Mask
#define ALTERNATE_MODKEY Mod1Mask

#define SCROLL_UP Button4
#define SCROLL_DOWN Button5
#define SCROLL_LEFT 6
#define SCROLL_RIGHT 7

/* Макрос изменен для соответствия Niri: Mod+Ctrl переносит окно на другой тег */
#define TAGKEYS(KEY,TAG) \
    { MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
    { MODKEY|ControlMask,           KEY,      tag,            {.ui = 1 << TAG} }, \
    { Mod1Mask,                     KEY,      toggleview,     {.ui = 1 << TAG} }, \
    { MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* ─── Команды запуска (Commands) ─── */
static char dmenumon[2] = "0"; 
static const char *dmenucmd[] = { "rofi", "-show", "pinrun", NULL }; 
static const char *kittycmd[] = { "kitty", NULL };                 
static const char *bravecmd[] = { "brave", NULL };                 
static const char *fmcmd[]    = { "nautilus", NULL };              
static const char *lockcmd[]  = { "slock", NULL }; /* Утилита блокировки экрана */

/* ─── Скриншоты (Flameshot) ─── */
static const char *shotfull[]   = { "screenshot", "full", NULL };
static const char *shotscreen[] = { "screenshot", "region", NULL };
static const char *shotgui[]    = { "flameshot", "gui", NULL };
static const char *dpmscmd[]    = { "xset", "dpms", "force", "off", NULL };

/* ─── Кликабельные меню в баре (rafi) ─── */
static const BarItem baritems[] = {
    { "♪", "rafi audio" },
    { "ᯤ", "rafi wifi" },
    { "ᚼ", "rafi bt" },
    { NULL, "rafi bat" }, /* NULL = процент заряда батареи */
};

/* ─── Медиа и Яркость (X11) ─── */
static const char *upvol[]     = { "pactl", "set-sink-volume", "@DEFAULT_SINK@", "+5%",     NULL };
static const char *downvol[]   = { "pactl", "set-sink-volume", "@DEFAULT_SINK@", "-5%",     NULL };
static const char *mutevol[]   = { "pactl", "set-sink-mute",   "@DEFAULT_SINK@", "toggle",  NULL };
static const char *mutemic[]   = { "pactl", "set-source-mute", "@DEFAULT_SOURCE@", "toggle", NULL };
static const char *brupcmd[]   = { "brightnessctl", "set", "10%+", NULL };
static const char *brdowncmd[] = { "brightnessctl", "set", "10%-", NULL };
static const char *medplay[]   = { "playerctl", "play-pause", NULL };
static const char *mednext[]   = { "playerctl", "next", NULL };
static const char *medprev[]   = { "playerctl", "previous", NULL };

#if ZOOM
static const char *zoomin[] = { "vcompmgr", "-Z", "+0.15", NULL }; 
static const char *zoomout[] = { "vcompmgr", "-Z", "-0.15", NULL }; 
static const char *zoomreset[] = { "vcompmgr", "-Z", "1", NULL }; 
#endif

static const Key keys[] = {
    /* modifier                     key        function        argument */
    
    /* ─── Приложения (Applications) ─── */
    { MODKEY,                       XK_Return, spawn,          {.v = kittycmd } },
    { MODKEY,                       XK_space,  spawn,          {.v = dmenucmd } },
    { MODKEY,                       XK_b,      spawn,          {.v = bravecmd } },
    { MODKEY,                       XK_e,      spawn,          {.v = fmcmd } },
    { MODKEY|ALTERNATE_MODKEY,      XK_l,      spawn,          {.v = lockcmd } },
    { MODKEY,                       XK_p,      setlayout,      {.v = &layouts[0]} }, /* floating/overview */

    /* ─── Скриншоты (Screenshots) ─── */
    { ControlMask|ShiftMask,        XK_1,      spawn,          {.v = shotscreen } },
    { ControlMask|ShiftMask,        XK_2,      spawn,          {.v = shotfull } },
    { ControlMask|ShiftMask,        XK_3,      spawn,          {.v = shotgui } },

    /* ─── Мультимедиа (Media & Brightness Controls) ─── */
    { 0, XF86XK_AudioRaiseVolume,              spawn,          {.v = upvol } },
    { 0, XF86XK_AudioLowerVolume,              spawn,          {.v = downvol } },
    { 0, XF86XK_AudioMute,                     spawn,          {.v = mutevol } },
    { 0, XF86XK_AudioMicMute,                  spawn,          {.v = mutemic } },
    { 0, XF86XK_AudioPlay,                     spawn,          {.v = medplay } },
    { 0, XF86XK_AudioPause,                    spawn,          {.v = medplay } },
    { 0, XF86XK_AudioNext,                     spawn,          {.v = mednext } },
    { 0, XF86XK_AudioPrev,                     spawn,          {.v = medprev } },
    { 0, XF86XK_MonBrightnessUp,               spawn,          {.v = brupcmd } },
    { 0, XF86XK_MonBrightnessDown,             spawn,          {.v = brdowncmd } },

    /* ─── Управление окнами (Window Movement and Focus) ─── */
    { MODKEY,                       XK_q,      killclient,     {0} }, /* Close window (Mod+Q) */

#if DIRECTIONAL_FOCUS
    /* Фокус стрелками и Hjkl */
    { MODKEY,                       XK_Left,   focusdir,       {.i = 0 } }, 
    { MODKEY,                       XK_Right,  focusdir,       {.i = 1 } }, 
    { MODKEY,                       XK_Up,     focusdir,       {.i = 2 } }, 
    { MODKEY,                       XK_Down,   focusdir,       {.i = 3 } }, 
    { MODKEY,                       XK_h,      focusdir,       {.i = 0 } }, 
    { MODKEY,                       XK_l,      focusdir,       {.i = 1 } }, 
    { MODKEY,                       XK_k,      focusdir,       {.i = 2 } }, 
    { MODKEY,                       XK_j,      focusdir,       {.i = 3 } }, 
    { MODKEY,                       XK_Home,   focusfirst,     {0} },
    { MODKEY,                       XK_End,    focuslast,      {0} },
#else
    /* Фолбэк на классический стэк, если фокус по направлениям выключен */
    { MODKEY,                       XK_j,      focusstack,     {.i = +1 } },
    { MODKEY,                       XK_k,      focusstack,     {.i = -1 } },
#endif

    /* ─── Overview (обзор ближайших окон, требует picom-overview) ─── */
#if OVERVIEW
    { MODKEY,                       XK_o,      toggleoverview, {0} }, /* Mod+O: overview; Esc/Mod+O — выход */
#endif

    /* ─── Управление макетами и режимами (Layout & Modes) ─── */
    { MODKEY|ShiftMask,             XK_b,      togglebar,      {0} }, /* Скрытие панели вынесено на Mod+Shift+B, чтобы освободить Mod+B для браузера */
    { MODKEY|ShiftMask,             XK_Return, swapmaster,     {0} },
    { MODKEY|ShiftMask,             XK_h,      setmfact,       {.f = -0.05} },
    { MODKEY|ShiftMask,             XK_l,      setmfact,       {.f = +0.05} },
    { MODKEY,                       XK_t,      togglefloating, {0} }, /* Toggle floating (Mod+T) */
    { MODKEY,                       XK_f,      setlayout,      {.v = &layouts[2]} }, /* Maximize (Monocle Layout) */
    { MODKEY|ControlMask,           XK_f,      setlayout,      {.v = &layouts[2]} }, /* Niri: expand column */
    { MODKEY,                       XK_w,      setlayout,      {.v = &layouts[1]} }, /* Возврат к тайлингу (Mod+W) */
#if FULLSCREEN
    { MODKEY|ShiftMask,             XK_f,      togglefullscr,  {0} }, /* Настоящий фуллскрин */
#endif
#if INFINITE_TAGS
    { MODKEY,                       XK_c,      centerwindow,   {0} }, /* Отцентровать окно (Mod+C) */
    { MODKEY|ControlMask,           XK_c,      centerwindow,   {0} }, /* Niri: center visible columns */
#endif
    { MODKEY|ShiftMask,             XK_minus,  moveresize,     {.v = (int []){ 0, 0, 0, -RESIZE_WITH_KEYBOARD_STEP }}},
    { MODKEY|ShiftMask,             XK_equal,  moveresize,     {.v = (int []){ 0, 0, 0, RESIZE_WITH_KEYBOARD_STEP }}},
    { MODKEY|ShiftMask,             XK_p,      spawn,          {.v = dpmscmd }}, /* Выключить мониторы */

    /* ─── Воркспейсы (Workspace Switching) ─── */
    { MODKEY,                       XK_Tab,    view,           {0} }, /* focus-workspace-previous */
    { MODKEY,                       XK_0,      view,           {0} },
    { MODKEY|ShiftMask,             XK_0,      tag,            {.ui = ~0 } },
    
    TAGKEYS(                        XK_1,                      0)
    TAGKEYS(                        XK_2,                      1)
    TAGKEYS(                        XK_3,                      2)
    TAGKEYS(                        XK_4,                      3)
    TAGKEYS(                        XK_5,                      4)
    TAGKEYS(                        XK_6,                      5)
    TAGKEYS(                        XK_7,                      6)
    TAGKEYS(                        XK_8,                      7)
    TAGKEYS(                        XK_9,                      8)

    /* ─── Выход (Exit / Power) ─── */
    { MODKEY|ShiftMask,             XK_q,      quit,           {0} },
    { ControlMask|ALTERNATE_MODKEY, XK_Delete, quit,           {0} }, /* Ctrl+Alt+Del для быстрого выхода */

#if INFINITE_TAGS
    { MODKEY,                       XK_Page_Up,   viewprev,       {0} },
    { MODKEY,                       XK_Page_Down, viewnext,       {0} },
#endif
    { MODKEY|ControlMask,           XK_equal,     resizescroll,   {.i = +1} },
    { MODKEY|ControlMask,           XK_minus,     resizescroll,   {.i = -1} },
#if MOVE_RESIZE_WITH_KEYBOARD
    { MODKEY|ControlMask,           XK_Down,   moveresize,     {.v = (int []){ 0, MOVE_WITH_KEYBOARD_STEP, 0, 0 }}}, 
    { MODKEY|ControlMask,           XK_Up,     moveresize,     {.v = (int []){ 0, -MOVE_WITH_KEYBOARD_STEP, 0, 0 }}}, 
    { MODKEY|ControlMask,           XK_Right,  moveresize,     {.v = (int []){ MOVE_WITH_KEYBOARD_STEP, 0, 0, 0 }}}, 
    { MODKEY|ControlMask,           XK_Left,   moveresize,     {.v = (int []){ -MOVE_WITH_KEYBOARD_STEP, 0, 0, 0 }}}, 
    { MODKEY|ControlMask,           XK_j,      moveresize,     {.v = (int []){ 0, MOVE_WITH_KEYBOARD_STEP, 0, 0 }}}, 
    { MODKEY|ControlMask,           XK_k,      moveresize,     {.v = (int []){ 0, -MOVE_WITH_KEYBOARD_STEP, 0, 0 }}}, 
    { MODKEY|ControlMask,           XK_l,      moveresize,     {.v = (int []){ MOVE_WITH_KEYBOARD_STEP, 0, 0, 0 }}}, 
    { MODKEY|ControlMask,           XK_h,      moveresize,     {.v = (int []){ -MOVE_WITH_KEYBOARD_STEP, 0, 0, 0 }}}, 
    { MODKEY|ControlMask,           XK_Home,   movefirst,      {0} },
    { MODKEY|ControlMask,           XK_End,    movelast,       {0} },
    { MODKEY|ControlMask|ShiftMask, XK_Down,   moveresize,     {.v = (int []){ 0, 0, 0, RESIZE_WITH_KEYBOARD_STEP }}}, 
    { MODKEY|ControlMask|ShiftMask, XK_Up,     moveresize,     {.v = (int []){ 0, 0, 0, -RESIZE_WITH_KEYBOARD_STEP }}}, 
    { MODKEY|ControlMask|ShiftMask, XK_Right,  moveresize,     {.v = (int []){ 0, 0, RESIZE_WITH_KEYBOARD_STEP, 0 }}}, 
    { MODKEY|ControlMask|ShiftMask, XK_Left,   moveresize,     {.v = (int []){ 0, 0, -RESIZE_WITH_KEYBOARD_STEP, 0 }}}, 
    { MODKEY|ControlMask|ShiftMask, XK_Left,   tagmon,         {.i = 0 }},
    { MODKEY|ControlMask|ShiftMask, XK_Right,  tagmon,         {.i = 1 }},
    { MODKEY|ControlMask|ShiftMask, XK_Up,     tagmon,         {.i = 0 }},
    { MODKEY|ControlMask|ShiftMask, XK_Down,   tagmon,         {.i = 1 }},
#endif

#if INFINITE_TAGS
    { MODKEY,                       XK_r,      homecanvas,       {0} }, 
    { MODKEY|ShiftMask,             XK_Left,   movecanvas,       {.i = 0} }, 
    { MODKEY|ShiftMask,             XK_Right,  movecanvas,       {.i = 1} }, 
    { MODKEY|ShiftMask,             XK_Up,     movecanvas,       {.i = 2} }, 
    { MODKEY|ShiftMask,             XK_Down,   movecanvas,       {.i = 3} }, 
    { MODKEY|ControlMask,           XK_z,      pinwindow,        {0} },
#endif
    { MODKEY,                       XK_equal,  setmfact,       {.f = +0.05} },
    { MODKEY,                       XK_minus,  setmfact,       {.f = -0.05} },
};

/* button definitions */
static const Button buttons[] = {
    /* click                event mask      button          function        argument */
#if INFINITE_TAGS
  { ClkRootWin,           MODKEY|ShiftMask, Button1,        movecanvasmouse,     {.f = 1.5 } }, 
  { ClkClientWin,         MODKEY|ShiftMask, Button1,        movecanvasmouse,     {.f = 1.5 } },
  { ClkRootWin,           0,                Button1,        movecanvasmouse,     {.f = 1.5 } },
#endif
    /* ─── Тачпад / колесо мыши (niri-подобные жесты) ─── */
    { ClkRootWin,           MODKEY,           SCROLL_UP,      resizescroll,   {.i = +1} },
    { ClkRootWin,           MODKEY,           SCROLL_DOWN,    resizescroll,   {.i = -1} },
    { ClkClientWin,         MODKEY,           SCROLL_UP,      resizescroll,   {.i = +1} },
    { ClkClientWin,         MODKEY,           SCROLL_DOWN,    resizescroll,   {.i = -1} },
    { ClkRootWin,           MODKEY|ControlMask, SCROLL_UP,    viewprev,       {0} },
    { ClkRootWin,           MODKEY|ControlMask, SCROLL_DOWN,  viewnext,       {0} },
    { ClkClientWin,         MODKEY|ControlMask, SCROLL_UP,    viewprev,       {0} },
    { ClkClientWin,         MODKEY|ControlMask, SCROLL_DOWN,  viewnext,       {0} },
    { ClkRootWin,           MODKEY,           SCROLL_LEFT,    focusdir,       {.i = 0} },
    { ClkRootWin,           MODKEY,           SCROLL_RIGHT,   focusdir,       {.i = 1} },
    { ClkClientWin,         MODKEY,           SCROLL_LEFT,    focusdir,       {.i = 0} },
    { ClkClientWin,         MODKEY,           SCROLL_RIGHT,   focusdir,       {.i = 1} },
    { ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
    { ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
    { ClkWinTitle,          0,              Button2,        swapmaster,     {0} },
    { ClkStatusText,        0,              Button2,        spawn,          {.v = kittycmd } },
    { ClkBarItem,           0,              Button1,        spawn,          {0} },
    { ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
    { ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
    { ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
    { ClkTagBar,            0,              Button1,        view,           {0} },
    { ClkTagBar,            0,              Button3,        toggleview,     {0} },
    { ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
    { ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};