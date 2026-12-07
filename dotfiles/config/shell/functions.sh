
#
# functions.sh
#

mkcd() {
    mkdir -p -- "$1" && cd -- "$1"
}

hh() {
    df -h "$HOME"
    printf '\nSome heavy files:\n'
    du -ht 100M "$HOME" 2>/dev/null | sort -hr
}

hr() {
    df -h /
    printf '\nSome heavy files:\n'
    du -ht 100M \
        --exclude=/home \
        --exclude=/media \
        / 2>/dev/null | sort -hr
}

ytmp3() {
    if [[ $# -ne 1 ]]; then
        echo "Usage: ytmp3 <youtube-url>" >&2
        return 1
    fi

    yt-dlp \
        --extract-audio \
        --audio-format mp3 \
        --audio-quality 0 \
        --output "%(title)s.%(ext)s" \
        --no-playlist \
        "$1"
}

cpallhere() {
    local file

    while IFS= read -r -d '' file; do
        printf '[%s]\n' "$file"

        if file --mime-encoding "$file" | grep -q 'binary'; then
            printf '<binary>\n'
        else
            cat -- "$file"
            printf '\n'
        fi

        printf '\n'
    done < <(find . -type f -print0) | xclip -selection clipboard
}

