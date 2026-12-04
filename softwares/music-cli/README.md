# music-cli

`music-cli` is a command-line tool for maintaining a ranked MP3 library and keeping its database and cmus playlists in sync. It can check library integrity, scan files into the database, find songs by title, change song ranks and scores, organize files, generate cmus playlists, and start or control playback through cmus.

## Features

- **Library integrity checks** detect missing, untracked, misplaced, and duplicate MP3 files.
- **Database scanning** discovers new files and can reconcile removed files with the database.
- **Song search** returns up to five title matches, with case-insensitive and common Latin-accent-insensitive matching.
- **Rank and score management** updates a song's database metadata; changing a rank also moves its file.
- **Library organization** moves tracked files into the directory matching their database rank, with a dry-run mode.
- **cmus playlist generation** writes the five rank playlists and the aggregate `S+` and `A+` playlists.
- **cmus integration** supports playing songs, querying the currently playing song, and starting cmus after checking and syncing the library.

## Requirements

Build requirements:

- A C++17 compiler
- GNU Make
- SQLite 3 development headers and library
- utf8proc development headers and library

Runtime requirements depend on the commands you use:

- `cmus` and `cmus-remote` for playback, current-song operations, and `run`
- A terminal emulator for `run --new-window`
- `notify-send` (or a compatible configured notification command) for `--notify`

On Arch Linux, the typical packages are:

```sh
sudo pacman -S --needed base-devel sqlite libutf8proc cmus libnotify
```

The default new-window terminal is `st -e`. Install `st` or configure another terminal command before using `run --new-window`.

## Build and install

Build the executable from the project root:

```sh
make
```

The executable is created at:

```text
build/bin/music-cli
```

Install it to `~/.local/bin/music-cli`:

```sh
make install
```

Ensure `~/.local/bin` is in your `PATH`, then verify the command:

```sh
music-cli --help
```

To remove build artifacts:

```sh
make clean
```

## Configuration

Default paths and external commands are defined in the root `config.mk`:

| Setting | Default | Purpose |
|---|---|---|
| `MUSIC_DIR` | `/media/Music` | Root of the ranked music directory |
| `PLAYLISTS_DIR` | `~/.config/cmus/playlists` | cmus playlist output directory |
| `DB_PATH` | `~/.local/share/cmus/music.db` | SQLite database file |
| `TERMINAL` | `st -e` | Command prefix used by `run --new-window` |
| `NOTIFY` | `notify-send` | External notification command used by `--notify` |

The values in `config.mk` are compiled into the executable as defaults. Each setting can be overridden at runtime with its corresponding environment variable:

| Environment variable | Overrides |
|---|---|
| `MUSIC_CLI_MUSIC_DIR` | `MUSIC_DIR` |
| `MUSIC_CLI_PLAYLISTS_DIR` | `PLAYLISTS_DIR` |
| `MUSIC_CLI_DB_PATH` | `DB_PATH` |
| `MUSIC_CLI_TERMINAL` | `TERMINAL` |
| `MUSIC_CLI_NOTIFY` | `NOTIFY` |

For example, use a separate library and database for a one-off command:

```sh
MUSIC_CLI_MUSIC_DIR="$HOME/Music" \
MUSIC_CLI_DB_PATH="$HOME/.local/share/music-cli/test.db" \
MUSIC_CLI_PLAYLISTS_DIR="$HOME/.config/cmus/test-playlists" \
music-cli scan --yes
```

A leading `~` in configured paths is expanded using `$HOME`. Empty environment-variable values do not replace the configured defaults.

To change the compiled defaults, edit `config.mk` and rebuild:

```sh
make clean
make
```

## Music library layout

The music directory must exist and contain up to five rank directories. Songs are MP3 files placed directly inside one of those directories:

```text
Music/
├── SS/
│   └── Song One.mp3
├── S/
│   └── Song Two.mp3
├── A/
│   └── Song Three.mp3
├── B/
│   └── Song Four.mp3
└── C/
    └── Song Five.mp3
```

The rank order is:

```text
SS > S > A > B > C
```

The program examines files directly inside these rank directories; it does not recursively scan subdirectories. Files with a non-MP3 extension, subdirectories, and non-regular files are reported as warnings and are not added as songs. The `.mp3` extension is recognized without regard to letter case.

Each database song record contains:

- `id`: an automatically assigned integer identifier
- `name`: the filename, including its `.mp3` extension
- `rank`: one of `SS`, `S`, `A`, `B`, or `C`
- `score`: an optional integer

A score of `0` to `100` is the documented convention, but the application accepts any integer representable by the C++ `int` type. A song without a score is displayed as `-`.

The SQLite database and its parent directory are created automatically when needed. The music directory itself must already exist.

## Quick start

1. Create the rank directories shown above and put MP3 files in them. For the default location, for example:

   ```sh
   mkdir -p /media/Music/{SS,S,A,B,C}
   ```

2. Point `MUSIC_DIR` (or `MUSIC_CLI_MUSIC_DIR`) at that directory.
3. Scan the library and review the proposed changes:

   ```sh
   music-cli scan
   ```

   Answer `y` or `yes` to apply the proposed additions and removals. Pressing Enter, entering another answer, or sending end-of-file aborts the operation.

4. Check the result:

   ```sh
   music-cli check
   ```

5. Find a song and optionally manage its metadata:

   ```sh
   music-cli get "song title"
   music-cli rank 12 A
   music-cli rate 12 90
   ```

6. Generate playlists and start cmus:

   ```sh
   music-cli playlist-sync
   music-cli run
   ```

`scan --yes` automatically adds new songs but never removes database entries for files that are no longer present. Use plain `scan` when you want to review and approve both additions and removals.

## Commands

```text
usage: music-cli <command> [args] [--quiet] [--notify]

check
get <query|--current> [--<id|name|rank|score>-only]
organize [--dry-run]
play <id|query>
playlist-sync
rank <id|--current> <SS|S|A|B|C>
rate <id|--current> <score>
run [--new-window]
scan [--yes]
```

### `check`

Compare the database with the files currently on disk:

```sh
music-cli check
```

The command reports these integrity errors:

- **Missing:** a database song has no corresponding file in its recorded rank directory.
- **Untracked:** an MP3 file exists in a rank directory but has no database record.
- **Misplaced:** a tracked file exists in a different rank directory from the rank stored in the database.
- **Duplicate:** the same MP3 filename exists in more than one rank directory.

Subdirectories, non-MP3 files, and non-regular files are warnings rather than integrity errors. Warnings alone do not make `check` fail.

### `get`

Search song titles and display up to five closest matches:

```sh
music-cli get "ordinary life"
```

Matching is ASCII case-insensitive and handles common Latin-1 accents (for example, `Été` can match `ete`). It is not full Unicode case folding. Exact matches rank ahead of prefixes, prefixes ahead of substrings, and substrings ahead of fuzzy matches. The result ordering is based on match quality and deterministic tie-breakers.

Print only one field from the best match:

```sh
music-cli get "ordinary life" --id-only
music-cli get "ordinary life" --name-only
music-cli get "ordinary life" --rank-only
music-cli get "ordinary life" --score-only
```

Only one `--*-only` selector may be used at a time. Without a selector, all matches are printed in a table.

Get the song currently playing in cmus:

```sh
music-cli get --current
music-cli get --current --name-only
```

Current-song lookup requires `cmus-remote` to be available and cmus to report a current file.

### `organize`

Move tracked songs whose files are in the wrong rank directory to the directory specified by the database:

```sh
music-cli organize --dry-run
music-cli organize
```

`--dry-run` displays the planned moves without changing files. Duplicate filenames are skipped and reported for manual resolution. Songs whose files are missing are not moved. This command does not add untracked files to the database; use `scan` for that.

### `play`

Play a song in an already-running cmus instance, by database ID or title:

```sh
music-cli play 12
music-cli play "ordinary life"
```

A numeric argument is interpreted as a song ID. A non-numeric argument is matched against song titles. The selected song must have a file at its database rank, and `cmus-remote` must be able to communicate with cmus. `play` does not start cmus; use `run` to start it.

### `playlist-sync`

Rewrite the cmus playlists from the database:

```sh
music-cli playlist-sync
```

The command writes seven playlist files in `PLAYLISTS_DIR` (default `~/.config/cmus/playlists`):

| Playlist | Songs included |
|---|---|
| `SS` | Songs ranked SS |
| `S` | Songs ranked S |
| `A` | Songs ranked A |
| `B` | Songs ranked B |
| `C` | Songs ranked C |
| `S+` | Songs ranked SS or S |
| `A+` | Songs ranked SS, S, or A |

Each playlist contains absolute file paths, one per line. Database entries whose files are absent from their recorded rank directory are skipped with a warning. The command also removes a playlist file named `default` from the configured playlist directory if one exists.

If cmus is running, it may overwrite playlist files when it exits; the command warns about this. For a fresh sync before starting cmus, use `run`.

### `rank`

Change a song's rank and move its file to the matching rank directory:

```sh
music-cli rank 12 SS
music-cli rank 12 A
```

Ranks are case-insensitive. The command requires the song's file to exist in its current database rank directory. If the song is already at the requested rank, no move is performed.

Change the rank of the currently playing song:

```sh
music-cli rank --current A
```

The `--current` form requires cmus to report a currently playing file that is present in the database.

### `rate`

Set a song's score:

```sh
music-cli rate 12 90
music-cli rate 12 100
```

Scores are parsed as integers. The application does not enforce a 0–100 range; that range is a convention only.

Set the score of the currently playing song:

```sh
music-cli rate --current 95
```

The `--current` form requires cmus to report a currently playing file that is present in the database.

### `run`

Check the library, synchronize playlists, and then start cmus:

```sh
music-cli run
```

`run` refuses to start if cmus is already running or if the full integrity check reports errors. Fix integrity errors first (for example, with `scan` or `organize`, as appropriate). Warnings do not by themselves prevent launch.

By default, cmus is launched in the current terminal. Use a new terminal window with:

```sh
music-cli run --new-window
```

The new-window form executes the configured `TERMINAL` command followed by `cmus`. Configure a terminal command that accepts `cmus` as its command argument.

### `scan`

Compare the database with the MP3 files on disk:

```sh
music-cli scan
```

Without `--yes`, the command displays additions and removals and asks for confirmation. Confirming applies both additions and removals to the database. Declining leaves the database unchanged.

Use `--yes` to apply additions automatically while preserving existing database entries for files that are no longer on disk:

```sh
music-cli scan --yes
```

`--yes` never deletes database records. It reports any missing-file records it leaves unapplied. Duplicate filenames and misplaced files must be resolved before the scan can proceed. If the database is empty and no MP3 files are found, the command exits with an error.

## Global options

The global options can be placed after the command and its arguments:

| Option | Behavior |
|---|---|
| `--quiet` | Suppress informational, success, and warning output. Errors are still shown. |
| `--notify` | Send the command's collected output as a desktop notification when the command exits. If notification delivery fails, output is printed normally. |
| `--help` | With no command, display the usage and command list and exit successfully. |

Examples:

```sh
music-cli check --quiet
music-cli scan --yes --quiet
music-cli get "ordinary life" --notify
```

## Exit status and errors

Commands return a non-zero exit status when an operation cannot be completed or a required check fails. Examples include an unavailable or corrupted database, an empty library (for commands other than `scan`), invalid arguments, library integrity errors, and unavailable cmus for operations that need it.

`--quiet` does not hide errors. When diagnosing a failed command, omit `--quiet` to see informational context and warnings as well.

## Notes

made by 0xK92JL4 with the help of Claude
version 1.0.0
