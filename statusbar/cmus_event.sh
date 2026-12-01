#!/usr/bin/env bash

PID_FILE="${XDG_RUNTIME_DIR:-/tmp}/status_bar_${UID}.pid"

[[ -r $PID_FILE ]] || exit 0

IFS= read -r pid < "$PID_FILE"

[[ $pid =~ ^[0-9]+$ ]] || exit 0

kill -USR1 "$pid" 2>/dev/null || true

