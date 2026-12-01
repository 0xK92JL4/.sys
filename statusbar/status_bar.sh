#!/usr/bin/env bash

STATUS_DIR="$HOME/.sys/statusbar"
PID_FILE="${XDG_RUNTIME_DIR:-/tmp}/status_bar_${UID}.pid"

SEPARATOR="┆"

update_status() {
    local time_str updates song status module

    time_str=$("$STATUS_DIR/time.sh")
    updates=$("$STATUS_DIR/new_package_count.sh")
    song=$("$STATUS_DIR/current_song.sh")

    status=

    for module in "$song" "$updates" "$time_str"; do
        [[ -n $module ]] || continue

        if [[ -n $status ]]; then
            status+=" $SEPARATOR "
        fi

        status+=$module
    done

    xsetroot -name "$status"
}

cleanup() {
    if [[ -f $PID_FILE ]] && [[ $(<"$PID_FILE") == "$$" ]]; then
        rm -f "$PID_FILE"
    fi
}

#
# MAIN
#

# Store PID for reload
printf '%s\n' "$$" > "$PID_FILE"

trap cleanup EXIT
trap 'exit 0' INT TERM
trap update_status USR1

update_status

while true; do
    seconds_until_next_minute=$((60 - 10#$(date +%S)))
    sleep "$seconds_until_next_minute"
    update_status
done

