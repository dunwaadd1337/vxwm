# vxwm

vxwm - Versatile X Window Manager for X11 forked from `dwm`.

## About

vxwm represents a significantly enhanced version of `dwm` that maintains its
lightweight nature while offering modular flexibility. Instead of manually
applying patches, you can toggle pre-installed features directly in the
configuration by switching values between 0 and 1, it is all manageable via
`modules.h`.

The defining feature of vxwm is its implementation of infinite tags. While
traditional tiling managers act like a slide projector, swapping one static view
for another, vxwm treats the screen as a viewport over a vast, continuous
canvas. Windows aren't hidden or layered; they exist on an infinite surface, and
you simply move your perspective across it. You can slide your view to find more
space, snap focus to a specific window, or return to the origin using the
homecanvas bind. Even though this sounds complex, this isn't resource hungry and
isn't hard to use.

### vxwm has repositories on

- [Codeberg](https://codeberg.org/wh1tepearl/vxwm)
- [GitHub (read-only mirror)](https://github.com/wh1tepearll/vxwm)

## Восстановление на другом ПК (мой форк)

Этот репозиторий — бэкап vxwm (исходники + рабочие `config.h` и `modules.h`) и
скриптов `rafi/`, а не полный бэкап рабочего стола. Чтобы перенести всё на
другой ПК, кроме клонирования нужны зависимости, раскладка файлов и
отсутствующие конфиги (см. ниже).

Репозиторий overview: <https://github.com/dunwaadd1337/vxwm-overview>.

### Что внутри

- исходники vxwm и рабочие `config.h` / `modules.h` (уже с `OVERVIEW 1`,
  `rafi` в баре, каскадом плавающих окон и остальными правками);
- `rafi/` — `rafi`, `rofi-apps`, `pinrun`, `rafimenu`, `console.rasi`.

### Сборка и установка vxwm

Нужны `Xlib`, `Xft`, `Xinerama` и `make` (пакеты для Arch/Void/Gentoo — в
разделе «Build and Requirements» ниже).

```bash
git clone https://github.com/dunwaadd1337/vxwm.git
cd vxwm
make
sudo make clean install
```

`config.h` и `modules.h` уже лежат в репозитории, так что соберётся именно
ваша конфигурация. Бинарь и `rvx` ставятся в `/usr/local` (см. `config.mk`).

### Установка rafi

```bash
mkdir -p ~/.local/bin ~/.config/rofi/scripts
install -m755 rafi/rafi rafi/rofi-apps ~/.local/bin/
install -m755 rafi/pinrun rafi/rafimenu ~/.config/rofi/scripts/
install -m644 rafi/console.rasi ~/.config/rofi/config.rasi
install -m644 rafi/console.rasi ~/.local/bin/console.rasi
```

Копия `console.rasi` рядом с `rofi-apps` нужна, потому что `rofi-apps` ищет её
рядом с собой; `rafi` берёт `~/.config/rofi/config.rasi`.

### Overview (picom-overview)

```bash
git clone https://github.com/dunwaadd1337/vxwm-overview.git
cd vxwm-overview
./install.sh                  # готовые бинарники из dist/
./install.sh --build          # пересобрать picom из исходников (meson, ninja)
./install.sh --restore-config # поставить ~/.config/picom/picom.conf (с бэкапом)
```

- `dist/picom-overview` и `dist/vxwm` — сборка под Linux x86_64
  (CachyOS/Arch); на другом дистрибутиве или со старой glibc могут не
  запуститься — тогда используйте `--build` и сборку vxwm из этого репозитория.
- `install.sh` ставит `dist/vxwm` (снимок старее текущих исходников).
  Ставьте overview до сборки свежего vxwm либо после `install.sh` переустановите
  свежий бинарник: `sudo make clean install` в этом репозитории.
- `Mod+O` работает только при запущенном `picom-overview`; бинды zoom
  (`vcompmgr`) требуют установленного `vcompmgr`.
- `install.sh` без `--restore-config` не перезаписывает существующий
  `~/.config/picom/picom.conf`.

### Что вызывается из config.h и rafi

Помимо пакетов для сборки, на новом ПК должны быть программы:
`kitty`, `brave`, `nautilus`, `slock`, `rofi`, `python3`, `pactl`
(`libpulse`/PipeWire Pulse), `brightnessctl`, `playerctl`, `feh`, `plank`,
`flameshot`, `import` (ImageMagick), `nmcli` (NetworkManager), `wpctl`
(WirePlumber/PipeWire), `cal`, `xset`, `picom-overview`. Без них
соответствующие хоткеи, бар и меню `rafi` просто ничего не сделают.

### Чего в репозитории нет (нужно перенести отдельно)

- `~/.xinitrc`, `~/.xprofile`, `~/.Xresources` — запуск сессии, статус-бар
  (`xsetroot`), `PATH`, touchpad/touchegg, обои;
- скрипты из `~/.local/bin`: `screenshot`, `imgclip`, `flameshot`, `plank`
  (обёртка с `LD_PRELOAD`), `touchpad-setup.sh`, `start-touchegg.sh`,
  обёртки `picom` / `picom-overview`, `rofi` (временный shortcut);
- обои (путь к ним жёстко прописан в `.xprofile`) и `~/.fehbg`;
- конфиги остальных приложений (kitty, brave, helix, waybar и т.д.);
- `~/.config/picom/picom.conf` — копия есть в `vxwm-overview/config/`,
  ставится через `./install.sh --restore-config`.

В `config.h` жёстко прописан путь `/home/dynua/.local/bin/plank` в
`autostart`, а также вызовы `rafi` и `screenshot`; на ПК с другим именем
пользователя путь нужно поправить и пересобрать vxwm.

## Build and Requirements

In order to build vxwm you need the `Xlib`, `Xft`, `Xinerama` header files and some sort of `make`.

Arch Linux:

```bash
sudo pacman -Sy libx11 libxft libxinerama make
```

Void Linux:

```bash
sudo xbps-install -S libX11 libX11-devel libXft libXft-devel libXinerama libXinerama-devel make
```

Gentoo GNU/Linux:

```bash
doas emerge -av x11-libs/libX11 x11-libs/libXft x11-libs/libXinerama make
```

## Installation

Clone this repository and `cd` into it.

```bash
git clone https://codeberg.org/wh1tepearl/vxwm.git
cd vxwm
```

Edit `config.mk` to match your local setup (vxwm is installed into
the `/usr/local` namespace by default).

Afterwards enter the following commands to build and install vxwm:

```bash
make
# yes, run make first and only then
sudo make clean install
```

## Running vxwm

You will need `startx` utility installed.

Your `.xinitrc` should be something like this to start vxwm using `startx`:

```bash
#!/bin/sh

exec vxwm
```

If you want to restart vxwm without losing your session or for hot configuration
reload, add something like this to your `.xinitrc` should be something like this:

```bash
#!/bin/sh

vxwm &
exec sleep infinity
```

And then for restarting vxwm use the rvx utility.

In order to connect vxwm to a specific display, make sure that the `DISPLAY`
environment variable is set correctly, e.g.:

```bash
DISPLAY=:1 exec vxwm
```

> [!NOTE]
> This will start vxwm on display :1

In order to display status info in the bar, you can do something
like this in your `.xinitrc`:

```bash
while xsetroot -name "`date` `uptime | sed 's/.*,//'`"
do
	sleep 1
done &
exec vxwm
```

## Configuration

The configuration of vxwm is done by editing config.h and modules.h to match
your preferences and (re)compiling the source code.

### Adding custom keybinds

Add this to `config.h` and replace `yoursillyprogram` with the actual `cmd` that
will be executed in hte keybind (recommended adding it right before keys array):

```c
static const char *yoursillyprogramcmd[]  = { "yoursillyprogram", NULL };
```

If your cmd uses multiple arguments, you should write them like this:

```c
static const char *yoursillyprogramcmd[] = { "yoursillyprogram", "arg1", "arg2", NULL};
```

etc...

And then add this to keys massive:

```c
{ MODKEY|ShiftMask,	XK_u, spawn, {.v = yoursillyprogramcmd } }, 
```

### Modules

Enable/disable (0/1) modules you need/don't need, thats it.

> [!NOTE]
> After any change in config/modules recompile vxwm and restart using rvx.

## Acknowledgements

- `vxwm` was made by `wh1tepearl`, many thanks to [suckless.org] and the [dwm]
developers for making dwm in first place.
- Thanks 5element developer and hevel wayland compositor developers
for the inspiration of infinite tags.

Also try:

- hevel wayland compositor: <https://git.sr.ht/~dlm/hevel>
- 5element: <https://hg.sr.ht/~ohmu/5element>

## Community

- If you encounter any bugs - **please make an issue!**
- If you want something added - **please make an issue!**
- If you want to change something - **please make an issue!**
