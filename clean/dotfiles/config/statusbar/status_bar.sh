#!/usr/bin/env bash

STATUS_DIR="$(dirname "$(readlink -f "${BASH_SOURCE[0]}")")"
PID_FILE="${XDG_RUNTIME_DIR:-/tmp}/status_bar_${UID}.pid"
LOCK_FILE="${XDG_RUNTIME_DIR:-/tmp}/status_bar_${UID}.lock"

SEPARATOR="┆"

sleep_pid=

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
    [[ -n $sleep_pid ]] && kill "$sleep_pid" 2>/dev/null

    if [[ -f $PID_FILE ]] && [[ $(<"$PID_FILE") == "$$" ]]; then
        rm -f "$PID_FILE"
    fi
}

#
# MAIN
#

# Avoid duplicate launch
exec 9>"$LOCK_FILE"
flock -n 9 || exit 0

# Store PID for reload
printf '%s\n' "$$" > "$PID_FILE"

trap cleanup EXIT
trap 'exit 0' INT TERM
trap update_status USR1

update_status

REFRESH=5   # must divide 60 (REFRESH % 60 == 0)

while true; do
    printf -v now '%(%s)T' -1
    sleep $(( REFRESH - now % REFRESH )) 9>&- &
    sleep_pid=$!

    if wait "$sleep_pid"; then
        update_status
    else
        kill "$sleep_pid" 2>/dev/null
    fi

    sleep_pid=
done

