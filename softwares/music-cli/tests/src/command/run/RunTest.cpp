#include "../../TestSupport.h"

#include <fstream>
#include <iterator>

static fs::path createFakeTerminal(TestEnvironment &environment, const fs::path &marker)
{
    const fs::path script = environment.root() / "fake-terminal.sh";

    {
        std::ofstream file(script);
        if (!file)
            throw std::runtime_error("Cannot create fake terminal");

        file << "#!/bin/sh\n"
             << "if [ -f \"$MUSIC_CLI_PLAYLISTS_DIR/SS\" ]; then\n"
             << "  printf 'synced\\n' > '" << marker.string() << "'\n"
             << "fi\n"
             << "printf '%s\\n' \"$@\" >> '" << marker.string() << "'\n";
    }

    fs::permissions(
        script,
        fs::perms::owner_read | fs::perms::owner_write | fs::perms::owner_exec,
        fs::perm_options::replace);
    return script;
}

TEST_CASE("run --new-window syncs playlists before invoking the configured terminal")
{
    TestEnvironment environment;
    createScannedSong(environment, "Run Safe Launcher Song", "SS");

    const fs::path marker = environment.root() / "terminal-called.txt";
    const fs::path script = createFakeTerminal(environment, marker);
    environment.setTerminalCommand(script.string());

    // The fake terminal records the request and exits; it never launches cmus.
    const ProcessResult result = runCli({"run", "--new-window"});

    INFO("Output:\n" << result.output);
    CHECK(result.exitCode == 0);
    CHECK_FALSE(result.timedOut);
    REQUIRE(fs::exists(marker));

    std::ifstream markerFile(marker);
    const std::string markerContents(
        (std::istreambuf_iterator<char>(markerFile)),
        std::istreambuf_iterator<char>());

    CHECK(markerContents.find("synced") != std::string::npos);
    CHECK(markerContents.find("cmus") != std::string::npos);
}

TEST_CASE("run refuses to launch when the library has integrity errors")
{
    TestEnvironment environment;
    createScannedSong(environment, "Run Known Song", "SS");

    const fs::path marker = environment.root() / "terminal-called.txt";
    const fs::path script = createFakeTerminal(environment, marker);
    environment.setTerminalCommand(script.string());

    const fs::path untracked = environment.musicDir() / "A" / "Run Untracked Song.mp3";
    fs::create_directories(untracked.parent_path());

    std::ofstream file(untracked);
    REQUIRE(file.is_open());
    file.close();
    REQUIRE(fs::exists(untracked));

    const ProcessResult result = runCli({"run", "--new-window"});

    CHECK(result.exitCode != 0);
    CHECK_FALSE(result.timedOut);
    CHECK(result.output.find("not starting cmus") != std::string::npos);
    CHECK_FALSE(fs::exists(marker));
}

TEST_CASE("run refuses to launch a second cmus instance")
{
    TestEnvironment environment;
    createScannedSong(environment, "Run Already Active Song", "SS");
    environment.setCmusRunning(true);

    const fs::path marker = environment.root() / "terminal-called.txt";
    const fs::path script = createFakeTerminal(environment, marker);
    environment.setTerminalCommand(script.string());

    const ProcessResult result = runCli({"run", "--new-window"});

    CHECK(result.exitCode != 0);
    CHECK_FALSE(result.timedOut);
    CHECK(result.output.find("cmus is already running") != std::string::npos);
    CHECK_FALSE(fs::exists(marker));
}

TEST_CASE("run timeout terminates a hanging fake terminal process group")
{
    TestEnvironment environment;
    createScannedSong(environment, "Run Hanging Terminal Song", "SS");

    const fs::path script = environment.root() / "hanging-terminal.sh";
    const fs::path marker = environment.root() / "terminal-started.txt";
    {
        std::ofstream file(script);
        REQUIRE(file.good());
        file << "#!/bin/sh\n"
             << "echo started > '" << marker.string() << "'\n"
             << "sleep 10\n";
    }
    fs::permissions(
        script,
        fs::perms::owner_read | fs::perms::owner_write | fs::perms::owner_exec,
        fs::perm_options::replace);
    environment.setTerminalCommand(script.string());

    const ProcessResult result = runCli({"run", "--new-window"}, std::chrono::seconds(2));

    CHECK(result.timedOut);
    CHECK(fs::exists(marker));
}
