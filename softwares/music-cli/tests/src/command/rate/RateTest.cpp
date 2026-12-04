#include "../../TestSupport.h"

#include <string>

TEST_CASE("rate stores an integer score")
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Rate Score Song", "SS");

    const ProcessResult result = runCli({"rate", std::to_string(song.id), "87"});

    INFO("Output:\n" << result.output);
    CHECK(result.exitCode == 0);
    CHECK_FALSE(result.timedOut);

    const ProcessResult get = runCli({"get", song.title, "--score-only"});
    CHECK(get.exitCode == 0);
    CHECK_FALSE(get.timedOut);
    CHECK(get.output == "87\n");
}

TEST_CASE("rate accepts scores outside the conventional 0-100 range")
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Rate Unbounded Score Song", "SS");

    const ProcessResult high = runCli({"rate", std::to_string(song.id), "145"});
    REQUIRE(high.exitCode == 0);
    REQUIRE_FALSE(high.timedOut);

    const ProcessResult negative = runCli({"rate", std::to_string(song.id), "-12"});
    REQUIRE(negative.exitCode == 0);
    REQUIRE_FALSE(negative.timedOut);

    const ProcessResult get = runCli({"get", song.title, "--score-only"});
    CHECK(get.exitCode == 0);
    CHECK_FALSE(get.timedOut);
    CHECK(get.output == "-12\n");
}

TEST_CASE("rate rejects a non-integer score")
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Rate Invalid Score Song", "SS");

    const ProcessResult result = runCli({"rate", std::to_string(song.id), "high"});

    CHECK(result.exitCode != 0);
    CHECK_FALSE(result.timedOut);
    CHECK(result.output.find("invalid score: 'high'") != std::string::npos);
}

TEST_CASE("rate --current updates the song reported by cmus")
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Rate Current Song", "A");
    environment.setCmusRunning(true, song.path);

    const ProcessResult result = runCli({"rate", "--current", "91"});

    INFO("Output:\n" << result.output);
    CHECK(result.exitCode == 0);
    CHECK_FALSE(result.timedOut);

    const ProcessResult get = runCli({"get", song.title, "--score-only"});
    CHECK(get.exitCode == 0);
    CHECK_FALSE(get.timedOut);
    CHECK(get.output == "91\n");
}
