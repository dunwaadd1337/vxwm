#!/bin/sh

xrdb -merge ~/.Xresources
while xsetroot -name "$(date) $(uptime | sed 's/.*,//')"
do
	sleep 1
done &
vxwm &
exec sleep infinity
