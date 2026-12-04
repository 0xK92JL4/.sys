
#
# functions.sh
#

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

