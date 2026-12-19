#!/bin/sh
# Применяет ~/.config/touchpad.conf к тачпаду через xinput (libinput).
CONF="${XDG_CONFIG_HOME:-$HOME/.config}/touchpad.conf"
[ -f "$CONF" ] && . "$CONF"

DEVICE_MATCH="${DEVICE_MATCH:-Touchpad}"
id=$(xinput list --short 2>/dev/null | awk -v pat="$DEVICE_MATCH" '
    index($0, pat) && /pointer/ {
        if (match($0, /id=[0-9]+/)) {
            print substr($0, RSTART + 3, RLENGTH - 3);
            exit
        }
    }')

if [ -z "$id" ]; then
    echo "touchpad-setup: устройство с '$DEVICE_MATCH' не найдено" >&2
    exit 0
fi

setp() {
    prop="$1"
    shift
    xinput set-prop "$id" "$prop" "$@" 2>/dev/null || true
}

[ -n "${TAP_TO_CLICK:-}" ] && setp "libinput Tapping Enabled" "$TAP_TO_CLICK"
[ -n "${TAP_DRAG:-}" ] && setp "libinput Tapping Drag Enabled" "$TAP_DRAG"
[ -n "${TAP_DRAG_LOCK:-}" ] && setp "libinput Tapping Drag Lock Enabled" "$TAP_DRAG_LOCK"
[ -n "${NATURAL_SCROLL:-}" ] && setp "libinput Natural Scrolling Enabled" "$NATURAL_SCROLL"
[ -n "${DISABLE_WHILE_TYPING:-}" ] && setp "libinput Disable While Typing Enabled" "$DISABLE_WHILE_TYPING"
[ -n "${LEFT_HANDED:-}" ] && setp "libinput Left Handed Enabled" "$LEFT_HANDED"
[ -n "${MIDDLE_EMULATION:-}" ] && setp "libinput Middle Emulation Enabled" "$MIDDLE_EMULATION"
[ -n "${HORIZONTAL_SCROLL:-}" ] && setp "libinput Horizontal Scroll Enabled" "$HORIZONTAL_SCROLL"
[ -n "${SCROLL_PIXEL_DISTANCE:-}" ] && setp "libinput Scrolling Pixel Distance" "$SCROLL_PIXEL_DISTANCE"
[ -n "${ACCEL_SPEED:-}" ] && setp "libinput Accel Speed" "$ACCEL_SPEED"
[ -n "${SCROLL_METHOD:-}" ] && setp "libinput Scroll Method Enabled" $SCROLL_METHOD
[ -n "${CLICK_METHOD:-}" ] && setp "libinput Click Method Enabled" $CLICK_METHOD
[ -n "${ACCEL_PROFILE:-}" ] && setp "libinput Accel Profile Enabled" $ACCEL_PROFILE
