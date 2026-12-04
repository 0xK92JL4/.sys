#include "../../TestSupport.h"

#include <string>

TEST_CASE("get returns at most five closest matches")
{
    TestEnvironment environment;
    const std::vector<std::string> titles = {
        "Golden Ocean", "Golden Moon", "Golden Dream",
        "Golden Forest", "Golden River", "Golden Shadow"
    };
    const std::vector<std::string> ranks = {"SS", "S", "A", "B", "C", "SS"};

    for (std::size_t i = 0; i < titles.size(); ++i)
        createScannedSong(environment, titles[i], ranks[i]);

    const ProcessResult result = runCli({"get", "Golden"});

    INFO("Output:\n" << result.output);
    CHECK(result.exitCode == 0);
    CHECK_FALSE(result.timedOut);
    CHECK(countGetRows(result.output) == 5);
}

TEST_CASE("get supports id, name, rank and score only output")
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Selector Test Song", "SS");

    const ProcessResult id = runCli({"get", song.title, "--id-only"});
    const ProcessResult name = runCli({"get", song.title, "--name-only"});
    const ProcessResult rank = runCli({"get", song.title, "--rank-only"});
    const ProcessResult scoreBefore = runCli({"get", song.title, "--score-only"});

    INFO("id output: " << id.output);
    INFO("name output: " << name.output);
    INFO("rank output: " << rank.output);
    INFO("score output before rating: " << scoreBefore.output);

    CHECK(id.exitCode == 0);
    CHECK_FALSE(id.timedOut);
    CHECK(id.output == std::to_string(song.id) + "\n");
    CHECK(name.exitCode == 0);
    CHECK_FALSE(name.timedOut);
    CHECK(name.output == song.title + "\n");
    CHECK(rank.exitCode == 0);
    CHECK_FALSE(rank.timedOut);
    CHECK(rank.output == song.rank + "\n");
    CHECK(scoreBefore.exitCode == 0);
    CHECK_FALSE(scoreBefore.timedOut);
    CHECK(scoreBefore.output == "-\n");

    const ProcessResult rate = runCli({"rate", std::to_string(song.id), "73"});
    REQUIRE(rate.exitCode == 0);
    REQUIRE_FALSE(rate.timedOut);

    const ProcessResult scoreAfter = runCli({"get", song.title, "--score-only"});
    CHECK(scoreAfter.exitCode == 0);
    CHECK_FALSE(scoreAfter.timedOut);
    CHECK(scoreAfter.output == "73\n");
}

TEST_CASE("get rejects multiple field selectors")
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Selector Conflict Song", "SS");

    const ProcessResult result = runCli({
        "get", song.title, "--id-only", "--rank-only"
    });

    CHECK(result.exitCode != 0);
    CHECK_FALSE(result.timedOut);
    CHECK(result.output.find("choose only one") != std::string::npos);
}

TEST_CASE("get --current returns the song reported by cmus")
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Current Playing Song", "A");
    environment.setCmusRunning(true, song.path);

    const ProcessResult result = runCli({"get", "--current", "--id-only"});

    INFO("Output:\n" << result.output);
    CHECK(result.exitCode == 0);
    CHECK_FALSE(result.timedOut);
    CHECK(result.output == std::to_string(song.id) + "\n");
}

TEST_CASE("get --current fails cleanly when cmus is unavailable")
{
    TestEnvironment environment;
    createScannedSong(environment, "No Current Song", "A");

    const ProcessResult result = runCli({"get", "--current"});

    CHECK(result.exitCode != 0);
    CHECK_FALSE(result.timedOut);
    CHECK(result.output.find("cannot reach cmus") != std::string::npos);
}
