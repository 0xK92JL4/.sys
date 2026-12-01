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

# Avoid duplicate launch
LOCK_FILE="${XDG_RUNTIME_DIR:-/tmp}/status_bar_${UID}.lock"

exec 9>"$LOCK_FILE"
flock -n 9 || exit 0

# Store PID for reload
printf '%s\n' "$$" > "$PID_FILE"

trap cleanup EXIT
trap 'exit 0' INT TERM
trap update_status USR1

update_status

while true; do
    seconds_until_next_minute=$((60 - 10#$(date +%S)))

    sleep "$seconds_until_next_minute" &
    sleep_pid=$!

    wait_status=0
    wait "$sleep_pid" || wait_status=$?

    if (( wait_status == 0 )); then
        update_status
    fi
done
