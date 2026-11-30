#!/usr/bin/env bash

updates=$(checkupdates 2>/dev/null) || exit 0

count=$(awk 'NF { n++ } END { print n+0 }' <<< "$updates")

if (( count > 0 )); then
    printf '📥 %d\n' "$count"
fi

