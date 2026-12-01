#!/usr/bin/env bash

export TZ=Europe/Paris

url="https://www.google.com"
cache="${XDG_RUNTIME_DIR:-/tmp}/time_offset_${UID}"

sync_interval=300
retry_interval=30

offset=0
last_ok=0
last_try=0

if [[ -r $cache ]]; then
    read -r offset last_ok last_try < "$cache"

    [[ $offset =~ ^-?[0-9]+$ ]] || offset=0
    [[ $last_ok =~ ^[0-9]+$ ]] || last_ok=0
    [[ $last_try =~ ^[0-9]+$ ]] || last_try=0
fi

if (( EPOCHSECONDS - last_ok >= sync_interval &&
      EPOCHSECONDS - last_try >= retry_interval )); then

    before=$EPOCHSECONDS
    last_try=$before

    hdr=$(curl -fsSI --connect-timeout 2 --max-time 3 "$url" 2>/dev/null |
        tr -d '\r' |
        sed -n 's/^date: //Ip')

    if [[ -n $hdr ]] &&
        server=$(date -d "$hdr" +%s 2>/dev/null); then

        offset=$(( server - (before + EPOCHSECONDS) / 2 ))
        last_ok=$EPOCHSECONDS
    fi

    tmp=$(mktemp "${cache}.XXXXXX") || exit 1

    printf '%s %s %s\n' \
        "$offset" "$last_ok" "$last_try" > "$tmp"

    mv -f "$tmp" "$cache"
fi

if (( last_ok > 0 )); then
    printf '🕒 %(%H:%M)T\n' "$((EPOCHSECONDS + offset))"
else
    printf '🕒 XX:XX\n'
fi

