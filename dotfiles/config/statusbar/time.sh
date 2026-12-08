#!/usr/bin/env bash

export TZ=Europe/Paris

url="https://www.google.com"
cache="${XDG_RUNTIME_DIR:-/tmp}/time_base_${UID}"
bar_pid_file="${XDG_RUNTIME_DIR:-/tmp}/status_bar_${UID}.pid"

sync_interval=3600
retry_interval=30

get_uptime() { read -r up _ < /proc/uptime; up=${up%.*}; }
get_uptime

base=0 last_ok=0 last_try=0
if [[ -r $cache ]]; then
    read -r base last_ok last_try < "$cache"
    [[ $base =~ ^[0-9]+$ ]]     || base=0
    [[ $last_ok =~ ^[0-9]+$ ]]  || last_ok=0
    [[ $last_try =~ ^[0-9]+$ ]] || last_try=0
    (( last_try > up )) && base=0 last_ok=0 last_try=0
fi

sync_time() {
    local before=$up hdr server new_base=$base new_ok=$last_ok

    hdr=$(curl -fsSI --connect-timeout 2 --max-time 3 "$url" 2>/dev/null |
        tr -d '\r' |
        sed -n 's/^date: //Ip')

    if [[ -n $hdr ]] && server=$(date -d "$hdr" +%s 2>/dev/null); then
        get_uptime
        new_base=$(( server - (before + up) / 2 ))
        new_ok=$up
    fi

    printf '%s %s %s\n' "$new_base" "$new_ok" "$before" > "$cache.$$" &&
        mv -f "$cache.$$" "$cache"

    if (( new_ok != last_ok )) && [[ -r $bar_pid_file ]]; then
        read -r pid < "$bar_pid_file"
        [[ $pid =~ ^[0-9]+$ ]] && kill -USR1 "$pid" 2>/dev/null
    fi
}

if (( (last_ok == 0 || up - last_ok >= sync_interval) &&
      (last_try == 0 || up - last_try >= retry_interval) )); then
    ( flock -n 9 || exit 0; sync_time ) \
        9>"$cache.lock" >/dev/null 2>&1 &
    disown
fi

if (( last_ok > 0 )); then
    printf '🕒 %(%H:%M)T\n' "$((base + up))"
else
    printf '🕒 XX:XX\n'
fi

