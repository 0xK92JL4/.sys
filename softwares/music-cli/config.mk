#┌─────────────────────────────────────────────────────────────────────────────┐#
#│                                                                             │#
#│  config.mk                                                ▒▒▒▒    ▒▒▒▒      │#
#│                                                           ▒▒▒▒    ▒▒▒▒      │#
#│  By: 0xK92JL4                                                 ▒▒▒▒          │#
#│                                                             ▒▒▒▒▒▒▒▒        │#
#│  Created: 2026/11/24 16:59:36 by 0xK92JL4                   ▒▒▒▒▒▒▒▒        │#
#│  Updated: 2026/11/24 16:59:37 by 0xK92JL4                   ▒▒    ▒▒        │#
#│                                                                             │#
#└─────────────────────────────────────────────────────────────────────────────┘#

#
# music-cli defaults
#

# Paths
MUSIC_DIR     := /media/Music
PLAYLISTS_DIR := $(HOME)/.config/cmus/playlists
DB_PATH       := $(HOME)/.local/share/cmus/music.db

# External programs
TERMINAL      := st -e
NOTIFY        := notify-send

#
# overidden by env:
#   MUSIC_CLI_MUSIC_DIR
#   MUSIC_CLI_PLAYLISTS_DIR
#   MUSIC_CLI_DB_PATH
#   MUSIC_CLI_NOTIFY
#   MUSIC_CLI_TERMINAL
#
