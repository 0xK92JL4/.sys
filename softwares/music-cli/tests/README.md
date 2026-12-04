# music-cli tester

This directory contains the C++/doctest integration tests for `music-cli`.
The tests build and execute the real CLI as a subprocess, using temporary music
libraries and databases instead of the machine's real music collection.

## Requirements

The tester uses:

- a C++17 compiler (`c++` by default);
- GNU Make;
- the application's normal build dependencies: SQLite 3 and utf8proc;
- the doctest headers (the test runner defines the doctest implementation in
  `src/main.cpp`).

The project itself must be buildable from the parent directory. In particular,
its root `Makefile` and `config.mk` must be present.

## Build and run

From the project root:

```sh
make -C tests test
```

Or, from this directory:

```sh
make test
```

The `test` target first builds the application at `../build/bin/music-cli`,
then builds and runs `../build/bin/music-cli-tests`.

Useful targets:

```sh
make -C tests app       # build only the application
make -C tests all       # build only the test runner (does not run the tests)
make -C tests test      # build the application and run the tests
make -C tests test-v    # run doctest with successful assertions displayed
make -C tests clean     # remove test objects and the test-runner binary
make clean              # from the project root: remove the complete build/
```

`test-v` passes doctest's `--success` option. The regular `test` target prints
failures and the final summary without listing every successful assertion.

### Run selected tests

After building with `make -C tests test`, run the test executable directly to
use doctest's filters and options:

```sh
../build/bin/music-cli-tests --test-case="*get*"
../build/bin/music-cli-tests --test-suite=common
../build/bin/music-cli-tests --test-case="run refuses*"
../build/bin/music-cli-tests --help
```

The test runner also accepts a seed:

```sh
../build/bin/music-cli-tests --seed=12345
../build/bin/music-cli-tests --seed=12345 --test-case="*quiet*"
```

The seed is printed at startup. Tests that generate randomized song fixtures
use it so a failing generated case can be reproduced. When no seed is supplied,
the runner initializes it from the current time.

## Test layout

```text
 tests/
 ├── Makefile
 ├── test_config.mk
 └── src/
     ├── TestSupport.h / TestSupport.cpp
     ├── SongFactory.h / SongFactory.cpp
     ├── SongVocabulary.h
     ├── main.cpp
     ├── common/
     ├── config/
     └── command/
         ├── check/
         ├── get/
         ├── organize/
         ├── play/
         ├── playlist-sync/
         ├── rank/
         ├── rate/
         ├── run/
         └── scan/
```

### Shared test support

`TestSupport` provides the common integration-test infrastructure:

- `TestEnvironment` creates a unique directory under `/tmp` for each test,
  including isolated `music/`, `playlists/` and SQLite database paths.
- Environment variables are saved and restored when the fixture is destroyed.
- `createScannedSong()` creates an MP3 fixture in a rank directory, runs
  `scan --yes`, and returns its path, title, rank and database ID.
- `runCli()` starts the built application, captures combined stdout/stderr,
  returns the exit code and reports whether the process timed out. Its default
  timeout is 10 seconds; individual tests can choose a shorter timeout.
- The test executable is launched through the absolute path supplied by
  `MUSIC_CLI_TEST_BIN`, so tests do not accidentally run an installed copy of
  `music-cli` from `PATH`.

The tests run in one process and `TestEnvironment` temporarily changes that
process's environment. Do not run test cases concurrently unless the fixture
is changed to provide per-test process isolation.

### Command coverage

| Test area | Covered behavior |
|---|---|
| `check` | A synchronized library passes; missing, untracked, misplaced and duplicate MP3 files are reported as integrity errors. |
| `get` | Search is limited to five results; `--id-only`, `--name-only`, `--rank-only` and `--score-only` return the selected value; conflicting selectors fail; `--current` reads the current track. |
| `organize` | `--dry-run` reports a move without moving the file; normal execution moves it to its database rank; duplicate filenames are skipped and reported. |
| `play` | Unknown IDs fail before playback; a valid song ID is resolved but playback fails cleanly when cmus is unavailable. |
| `playlist-sync` | All seven playlists (`SS`, `S`, `A`, `B`, `C`, `S+`, `A+`) are written with the expected paths and rank membership; stale `default` is removed; missing files are skipped with a warning. |
| `rank` | A rank change updates the database and moves the file; unchanged and invalid ranks are handled; `--current` targets the track reported by cmus. |
| `rate` | Integer scores are persisted, including values outside the conventional 0–100 range; non-integers fail; `--current` rates the playing track. |
| `run` | `--new-window` synchronizes playlists before invoking the configured terminal; integrity errors and an already-running cmus prevent launch; a hanging launcher is terminated by the test timeout. |
| `scan` | `--yes` adds new files; it does not delete database entries whose files are missing. |
| Common CLI behavior | Usage and help output, unknown commands/options, missing arguments, unavailable/corrupted/empty databases, and `--quiet` success/error behavior. |
| Configuration | Environment fallback behavior and parsing of the configured terminal command. |

## External-process safety

The tests must not depend on a real cmus session or launch a real player.
`TestEnvironment` creates a fake `cmus-remote` executable in a temporary `bin/`
directory and prepends that directory to `PATH`. The fake command reports cmus as
stopped by default. Tests can simulate a running player and its current file
with `setCmusRunning()`.

The `play` tests intentionally exercise failure paths only. A successful
`play` test would require a controlled cmus-compatible service and is not part
of this integration suite.

The `run` tests use `--new-window` and configure a fake terminal command. The
fake terminal records its arguments and exits; it does not execute `cmus`. This
lets the test verify that playlist synchronization happens before launch
without starting an interactive player. The timeout test deliberately uses a
hanging fake launcher to verify that `runCli()` kills the child process group.

Do not replace these fakes with the real `cmus-remote`, terminal or cmus while
running the automated suite. In particular, do not add a test that invokes
`run` without controlling the launcher: `run` ultimately replaces its process
with cmus and is intended to remain interactive in normal use.

## Test configuration

`test_config.mk` supplies compile-time fallback values:

| Variable | Default |
|---|---|
| `MUSIC_DIR` | `./env/Music` |
| `PLAYLISTS_DIR` | `./env/playlists` |
| `DB_PATH` | `./env/music.db` |
| `TERMINAL` | `/usr/bin/echo` |
| `NOTIFY` | `/usr/bin/echo` |

The application reads the corresponding runtime environment variables:

- `MUSIC_CLI_MUSIC_DIR`
- `MUSIC_CLI_PLAYLISTS_DIR`
- `MUSIC_CLI_DB_PATH`
- `MUSIC_CLI_TERMINAL`
- `MUSIC_CLI_NOTIFY`

For integration tests, `TestEnvironment` sets the path variables to its own
temporary fixture directories and sets terminal/notification commands to safe
values. Tests that need a different terminal or database path should use the
fixture setters rather than changing the user's normal application
configuration.

The tester's Makefile links SQLite and utf8proc and compiles with C++17. If a
build fails because a header or library is missing, install the corresponding
development package using your distribution's package manager.

## Notes

Test suit started by 0xK92JL4 and continued by ChaGPT free version with Think
mode. Code additions has not currently been fully reviewed by the dev.
