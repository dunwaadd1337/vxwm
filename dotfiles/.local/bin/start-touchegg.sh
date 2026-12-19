#!/bin/sh
# Запуск Touchégg: daemon (читает жесты с тачпада) + client (выполняет действия в X11)
if ! pgrep -f '/usr/bin/touchegg.*--daemon' >/dev/null 2>&1; then
    setsid /usr/bin/touchegg --daemon </dev/null >/dev/null 2>&1 &
    i=0
    while [ "$i" -lt 15 ]; do
        pgrep -f '/usr/bin/touchegg.*--daemon' >/dev/null 2>&1 && break
        sleep 0.1
        i=$((i + 1))
    done
fi
if ! pgrep -f '^/usr/bin/touchegg( --quiet)?$' >/dev/null 2>&1; then
    setsid /usr/bin/touchegg --quiet </dev/null >/dev/null 2>&1 &
fi
