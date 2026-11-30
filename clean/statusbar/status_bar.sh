#!/usr/bin/env bash

PID_FILE="/tmp/status_bar.pid"
STATUS_DIR="$HOME/.sys/statusbar"
SEPARATOR="╎"

printf '%s\n' "$$" > "$PID_FILE"

listener_pid=

update_status() {
    local time_str updates song status module

    time_str=$("$STATUS_DIR/time.sh")
    updates=$("$STATUS_DIR/new_package_count.sh")
    song=$("$STATUS_DIR/current_song.sh")

    status=

    for module in "$updates" "$song" "$time_str"; do
        [[ -n $module ]] || continue

        if [[ -n $status ]]; then
            status+=" $SEPARATOR "
        fi

        status+=$module
    done

    xsetroot -name "$status"
}

cleanup() {
    if [[ -n $listener_pid ]]; then
        kill "$listener_pid" 2>/dev/null || true
        wait "$listener_pid" 2>/dev/null || true
    fi

    if [[ -f $PID_FILE ]] && [[ $(<"$PID_FILE") == "$$" ]]; then
        rm -f "$PID_FILE"
    fi
}

trap cleanup EXIT
trap 'exit 0' INT TERM
trap update_status USR1

# CMUS listener
main_pid=$$

(
    last_song=

    while true; do
        song=$(cmus-remote -Q 2>/dev/null |
            grep -E '^tag (artist|title) ')

        if [[ $song != "$last_song" ]]; then
            last_song=$song
            kill -USR1 "$main_pid" 2>/dev/null || exit
        fi

        sleep 5
    done
) &

listener_pid=$!

# Main loop
update_status

while true; do
    seconds_until_next_minute=$((60 - 10#$(date +%S)))
    sleep "$seconds_until_next_minute"
    update_status
done

