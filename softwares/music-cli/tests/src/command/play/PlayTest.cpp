#include "../../TestSupport.h"

TEST_CASE("play rejects an unknown song id without contacting cmus")
{
    TestEnvironment environment;
    createScannedSong(environment, "Play Existing Song", "SS");

    const ProcessResult result = runCli({"play", "2147483647"});

    INFO("Output:\n" << result.output);
    CHECK(result.exitCode != 0);
    CHECK_FALSE(result.timedOut);
    CHECK(result.output.find("no song with id 2147483647") != std::string::npos);
}

TEST_CASE("play resolves a valid song but reports that cmus is unavailable")
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Play Cmus Unavailable Song", "SS");

    // The test environment puts a fake cmus-remote first in PATH; it reports
    // cmus as stopped, so no real player is launched and the test cannot hang.
    const ProcessResult result = runCli({"play", std::to_string(song.id)});

    INFO("Output:\n" << result.output);
    CHECK(result.exitCode != 0);
    CHECK_FALSE(result.timedOut);
    CHECK(result.output.find("cannot reach cmus") != std::string::npos);
}
