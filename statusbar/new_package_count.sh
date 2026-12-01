#!/usr/bin/env bash

cache="${XDG_RUNTIME_DIR:-/tmp}/package_count_${UID}"

sync_interval=50
retry_interval=25

count=0
last_ok=0
last_try=0

if [[ -r $cache ]]; then
    read -r count last_ok last_try < "$cache"

    [[ $count =~ ^[0-9]+$ ]] || count=0
    [[ $last_ok =~ ^[0-9]+$ ]] || last_ok=0
    [[ $last_try =~ ^[0-9]+$ ]] || last_try=0
fi

if (( EPOCHSECONDS - last_ok >= sync_interval &&
      EPOCHSECONDS - last_try >= retry_interval )); then

    last_try=$EPOCHSECONDS

    updates=$(checkupdates 2>/dev/null)
    status=$?

    if (( status == 0 || status == 2 )); then
        count=$(awk 'NF { n++ } END { print n+0 }' <<< "$updates")
        last_ok=$EPOCHSECONDS
    fi

    tmp=$(mktemp "${cache}.XXXXXX") || exit 1

    printf '%s %s %s\n' \
        "$count" "$last_ok" "$last_try" > "$tmp"

    mv -f "$tmp" "$cache"
fi

if (( count > 0 )); then
    printf '📥 %d\n' "$count"
fi

