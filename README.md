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

Репозиторий самодостаточен для запуска vxwm: исходники и рабочие `config.h` /
`modules.h`, `dotfiles/` (настройки сессии, скрипты, обои, конфиги rofi/picom
и т.д.) и `restore.sh`. Отдельно лежит только picom-overview:
<https://github.com/dunwaadd1337/vxwm-overview> — `restore.sh` сам его
клонирует и ставит.

### Быстрый перенос

```bash
git clone https://github.com/dunwaadd1337/vxwm.git
cd vxwm
./restore.sh
# без picom-overview:        ./restore.sh --no-overview
# только разложить dotfiles: ./restore.sh --no-build
# собрать picom из исходников (не-Arch/старая glibc): ./restore.sh --build-picom
```

Что делает `restore.sh`:

1. Копирует `dotfiles/` в `$HOME` (существующие отличающиеся файлы сохраняет в
   `~/.vxwm-restore-backup-<дата-время>/`).
2. Клонирует `vxwm-overview` в `~/.local/share/vxwm-overview` и запускает его
   `install.sh` (`--build-picom` → `install.sh --build`).
3. Собирает vxwm и ставит его через `sudo make clean install` (в `/usr/local`,
   см. `config.mk`). `config.h` и `modules.h` уже лежат в репозитории.
4. Предупреждает о недостающих командах.

После этого перезайдите в X-сессию (`startx` или display manager). Скрипт
ничего не перезаписывает без бэкапа; `~/.config/picom/picom.conf` из
`dotfiles/` сохраняется, потому что `vxwm-overview/install.sh` запускается без
`--restore-config`.

### Что внутри

- `vxwm` (`config.h`, `modules.h`, `modules/overview/` и остальные модули);
- `dotfiles/` — раскладка копируется в `$HOME`:
  - `.xinitrc`, `.xprofile`, `.Xresources` — запуск сессии, статус-бар,
    touchpad/touchegg, обои;
  - `.config/rofi/` — `config.rasi`, `scripts/pinrun`, `scripts/rafimenu`,
    `pinned`;
  - `.config/picom/picom.conf`, `.config/touchpad.conf`,
    `.config/touchegg/touchegg.conf`;
  - `.config/kitty/`, `.config/helix/`, `.config/fastfetch/`, `.config/btop/`,
    `.config/foot/`, `.config/alacritty/`, `.config/cava/`;
  - `.local/bin/` — `rafi`, `rofi-apps`, `screenshot`, `imgclip`, `plank`,
    `picom`, `picom-overview`, `touchpad-setup.sh`, `start-touchegg.sh`;
  - `.local/lib/plank-noglow.so` — `LD_PRELOAD` для обёртки `plank`;
  - `wallpapper/wallhaven-vp3ry8.png`, `wallpapper/fish_autostart.png`;
- `restore.sh` — установка всего этого на новом ПК.

### Зависимости

Сборка vxwm: `Xlib`, `Xft`, `Xinerama`, `make` и компилятор (пакеты для
Arch/Void/Gentoo — в разделе «Build and Requirements» ниже).

Программы, которые вызываются из `config.h`, `rafi` и `.xprofile`:
`rofi`, `python3`, `kitty`, `brave`, `nautilus`, `slock`, `feh`, `plank`,
`flameshot`, `import` (ImageMagick), `xinput`, `xset`, `xrdb`, `xsetroot`,
`touchegg`, `nmcli` (NetworkManager), `wpctl` (WirePlumber/PipeWire), `pactl`
(PipeWire Pulse/libpulse), `playerctl`, `brightnessctl`, `cal`, `startx`.
Без них соответствующие хоткеи, бар и меню `rafi` просто ничего не сделают
(`restore.sh` выведет список недостающих команд).

Для `picom-overview` на не-Arch дистрибутиве или со старой glibc используйте
`./restore.sh --build-picom` (нужны `meson`, `ninja` и зависимости picom) —
готовый бинарник в `vxwm-overview/dist/` собран под Linux x86_64
(CachyOS/Arch).

### Чего в репозитории нет

- профили браузеров, SSH-ключи, токены и прочие личные данные;
- AppImage `flameshot` из `~/.local/opt/flameshot` (58 МБ) — используется
  пакет `flameshot` из PATH (`config.h` вызывает `flameshot gui`);
- временная обёртка `~/.local/bin/rofi` (shortcut для старого vxwm);
- SDDM/Noctalia-скрипты (`bg-daemon.sh`, `sddm-*.sh`) и прочие скрипты из
  `~/.local/bin`, не участвующие в запуске vxwm;
- системные настройки, шрифты и темы оформления.

`Mod+O` работает только при запущенном `picom-overview`; бинды zoom требуют
`vcompmgr`. Пути в `dotfiles/` сделаны переносимыми (`$HOME`, `~/...`);
`config.h` в `autostart` использует `$HOME/.local/bin/plank`.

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
