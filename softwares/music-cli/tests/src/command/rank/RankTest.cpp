#include "../../TestSupport.h"

#include <string>

TEST_CASE("rank updates the database rank and moves the song file")
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Rank Movement Song", "SS");
    const fs::path newPath = environment.musicDir() / "A" / song.path.filename();

    const ProcessResult result = runCli({"rank", std::to_string(song.id), "a"});

    INFO("Output:\n" << result.output);
    CHECK(result.exitCode == 0);
    CHECK_FALSE(result.timedOut);
    CHECK_FALSE(fs::exists(song.path));
    CHECK(fs::exists(newPath));

    const ProcessResult get = runCli({"get", song.title, "--rank-only"});
    CHECK(get.exitCode == 0);
    CHECK_FALSE(get.timedOut);
    CHECK(get.output == "A\n");
}

TEST_CASE("rank does not move a song when the requested rank is unchanged")
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Rank No Change Song", "B");

    const ProcessResult result = runCli({"rank", std::to_string(song.id), "B"});

    CHECK(result.exitCode == 0);
    CHECK_FALSE(result.timedOut);
    CHECK(fs::exists(song.path));
    CHECK(result.output.find("is already rank B") != std::string::npos);
}

TEST_CASE("rank rejects an unsupported rank without moving the file")
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Rank Invalid Target Song", "SS");

    const ProcessResult result = runCli({"rank", std::to_string(song.id), "D"});

    CHECK(result.exitCode != 0);
    CHECK_FALSE(result.timedOut);
    CHECK(fs::exists(song.path));
    CHECK(result.output.find("invalid rank 'D'") != std::string::npos);
}

TEST_CASE("rank --current uses the song reported by cmus")
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Rank Current Song", "SS");
    environment.setCmusRunning(true, song.path);

    const ProcessResult result = runCli({"rank", "--current", "S"});

    INFO("Output:\n" << result.output);
    CHECK(result.exitCode == 0);
    CHECK_FALSE(result.timedOut);
    CHECK_FALSE(fs::exists(song.path));
    CHECK(fs::exists(environment.musicDir() / "S" / song.path.filename()));
}
