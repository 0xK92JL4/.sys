#!/usr/bin/env bash

info=$(cmus-remote -Q 2>/dev/null) || exit 0

artist=
title=

while IFS= read -r line; do
    case "$line" in
        "tag artist "*) artist=${line#tag artist } ;;
        "tag title "*)  title=${line#tag title } ;;
    esac
done <<< "$info"

if [[ -n $artist && -n $title ]]; then
    printf '🎵 %s — %s\n' "$artist" "$title"
elif [[ -n $title ]]; then
    printf '🎵 %s\n' "$title"
fi

