#include "../TestSupport.h"

TEST_CASE("CLI displays usage when no command is provided" * doctest::test_suite("common"))
{
    TestEnvironment environment;

    const ProcessResult result = runCli({});

    CHECK(result.exitCode != 0);
    CHECK_FALSE(result.timedOut);
    CHECK(result.output.find("usage: music-cli") != std::string::npos);
}

TEST_CASE("CLI --help displays usage successfully" * doctest::test_suite("common"))
{
    TestEnvironment environment;

    const ProcessResult result = runCli({"--help"});

    CHECK(result.exitCode == 0);
    CHECK_FALSE(result.timedOut);
    CHECK(result.output.find("usage: music-cli") != std::string::npos);
}

TEST_CASE("CLI rejects an unknown command" * doctest::test_suite("common"))
{
    TestEnvironment environment;

    const ProcessResult result = runCli({"not-a-command"});

    CHECK(result.exitCode != 0);
    CHECK_FALSE(result.timedOut);
    CHECK(result.output.find("unknown command: not-a-command") != std::string::npos);
}

TEST_CASE("CLI rejects missing required command arguments" * doctest::test_suite("common"))
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Command Line Arguments Song", "SS");

    const std::vector<std::vector<std::string>> commands = {
        {"get"},
        {"play"},
        {"rank"},
        {"rank", std::to_string(song.id)},
        {"rate"},
        {"rate", std::to_string(song.id)}
    };

    for (const auto &args : commands)
    {
        const ProcessResult result = runCli(args);

        INFO("Command: " << args[0]);
        INFO("Output:\n" << result.output);

        CHECK(result.exitCode != 0);
        CHECK_FALSE(result.timedOut);
        CHECK(result.output.find("usage:") != std::string::npos);
    }
}

TEST_CASE("CLI rejects an option not supported by the selected command" * doctest::test_suite("common"))
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Command Line Unknown Option Song", "SS");

    const ProcessResult result = runCli({"get", song.title, "--unknown"});

    CHECK(result.exitCode != 0);
    CHECK_FALSE(result.timedOut);
    CHECK(result.output.find("unknown option for 'get': --unknown") != std::string::npos);
}
