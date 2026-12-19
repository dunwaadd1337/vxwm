#!/usr/bin/env bash
# Перенос настроек vxwm на другой ПК: dotfiles -> $HOME, сборка vxwm, picom-overview.
set -euo pipefail

REPO="$(cd "$(dirname "$(readlink -f "$0")")" && pwd)"
DOT="$REPO/dotfiles"
OVERVIEW_URL="https://github.com/dunwaadd1337/vxwm-overview.git"
OVERVIEW_DIR="${OVERVIEW_DIR:-$HOME/.local/share/vxwm-overview}"
DO_OVERVIEW=1
DO_BUILD=1
BUILD_PICOM=0

for arg in "$@"; do
	case "$arg" in
		--no-overview) DO_OVERVIEW=0 ;;
		--no-build) DO_BUILD=0 ;;
		--build-picom) BUILD_PICOM=1 ;;
		-h|--help)
			echo "usage: $0 [--no-overview] [--no-build] [--build-picom]"
			echo "  --no-overview  не клонировать и не ставить picom-overview"
			echo "  --no-build     только разложить dotfiles, не собирать vxwm"
			echo "  --build-picom  собрать picom-overview из исходников вместо dist/"
			exit 0
			;;
		*) echo "unknown option: $arg" >&2; exit 2 ;;
	esac
done

[ -d "$DOT" ] || { echo "dotfiles/ not found: $DOT" >&2; exit 1; }

# 1. dotfiles -> $HOME (существующие отличающиеся файлы бэкапятся)
backup="$HOME/.vxwm-restore-backup-$(date +%Y%m%d-%H%M%S)"
had_backup=0
while IFS= read -r -d '' src; do
	rel="${src#"$DOT"/}"
	dest="$HOME/$rel"
	mkdir -p "$(dirname "$dest")"
	if [ -e "$dest" ] && ! cmp -s "$src" "$dest"; then
		mkdir -p "$(dirname "$backup/$rel")"
		cp -a "$dest" "$backup/$rel"
		had_backup=1
	fi
	cp -a "$src" "$dest"
done < <(find "$DOT" -type f -print0)

if [ "$had_backup" = 1 ]; then
	echo "backup of replaced files: $backup"
fi
echo "installed dotfiles into $HOME"

# 2. picom-overview из отдельного публичного репозитория
if [ "$DO_OVERVIEW" = 1 ]; then
	picom_args=()
	[ "$BUILD_PICOM" = 1 ] && picom_args=(--build)
	if ! command -v git >/dev/null 2>&1; then
		echo "warning: git not found, skipping picom-overview" >&2
	elif [ -d "$OVERVIEW_DIR/.git" ]; then
		git -C "$OVERVIEW_DIR" pull --ff-only || echo "warning: could not update $OVERVIEW_DIR" >&2
		"$OVERVIEW_DIR/install.sh" "${picom_args[@]}"
	elif [ -e "$OVERVIEW_DIR" ]; then
		echo "warning: $OVERVIEW_DIR exists and is not a git repo, skipping picom-overview" >&2
	else
		mkdir -p "$(dirname "$OVERVIEW_DIR")"
		if git clone --depth 1 "$OVERVIEW_URL" "$OVERVIEW_DIR"; then
			"$OVERVIEW_DIR/install.sh" "${picom_args[@]}"
		else
			echo "warning: could not clone $OVERVIEW_URL, skipping picom-overview" >&2
		fi
	fi
fi

# 3. vxwm
if [ "$DO_BUILD" = 1 ]; then
	make -C "$REPO"
	if command -v sudo >/dev/null 2>&1; then
		SUDO=(sudo)
	elif command -v doas >/dev/null 2>&1; then
		SUDO=(doas)
	else
		echo "no sudo/doas: run manually: make -C '$REPO' && make -C '$REPO' clean install" >&2
		exit 1
	fi
	"${SUDO[@]}" make -C "$REPO" clean install
fi

# 4. проверка зависимостей (только предупреждения)
missing=()
for c in cc make rofi python3 kitty brave nautilus slock feh plank flameshot \
	import xinput xset xrdb xsetroot touchegg nmcli wpctl pactl playerctl \
	brightnessctl cal startx; do
	command -v "$c" >/dev/null 2>&1 || missing+=("$c")
done
if [ "${#missing[@]}" -gt 0 ]; then
	echo "missing commands (install packages for them): ${missing[*]}" >&2
fi

echo "done. log out and start the X session again (startx / display manager)."
