#!/usr/bin/env bash

cache="${XDG_RUNTIME_DIR:-/tmp}/package_count_${UID}"
bar_pid_file="${XDG_RUNTIME_DIR:-/tmp}/status_bar_${UID}.pid"
sync_interval=3600

count=0 last_ok=0 db_seen=0
if [[ -r $cache ]]; then
    read -r count last_ok db_seen < "$cache"
    [[ $count =~ ^[0-9]+$ ]]   || count=0
    [[ $last_ok =~ ^[0-9]+$ ]] || last_ok=0
    [[ $db_seen =~ ^[0-9]+$ ]] || db_seen=0
fi

refresh() {
    local db out rc n
    db=$(stat -c %Y /var/lib/pacman/local 2>/dev/null || echo 0)

    out=$(checkupdates 2>/dev/null); rc=$?
    (( rc == 0 || rc == 2 )) || return 0

    n=$(awk 'NF { n++ } END { print n+0 }' <<< "$out")
    printf '%s %s %s\n' "$n" "$EPOCHSECONDS" "$db" > "$cache.$$" &&
        mv -f "$cache.$$" "$cache"

    if [[ -r $bar_pid_file ]]; then
        read -r pid < "$bar_pid_file"
        [[ $pid =~ ^[0-9]+$ ]] && kill -USR1 "$pid" 2>/dev/null
    fi
}

db_now=$(stat -c %Y /var/lib/pacman/local 2>/dev/null || echo 0)

if [[ ! -e /var/lib/pacman/db.lck ]] &&
   { (( db_now != db_seen )) ||
     (( EPOCHSECONDS - last_ok >= sync_interval )); }; then
    ( flock -n 9 || exit 0; refresh ) \
        9>"$cache.lock" >/dev/null 2>&1 &
    disown
fi

(( count > 0 )) && printf '📥 %d\n' "$count"

