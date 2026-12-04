#include "../../TestSupport.h"

#include <fstream>

TEST_CASE("check accepts a synchronized library")
{
    TestEnvironment environment;
    createScannedSong(environment, "Check Song Present", "SS");

    const ProcessResult result = runCli({"check"});

    INFO("Output:\n" << result.output);
    CHECK(result.exitCode == 0);
    CHECK_FALSE(result.timedOut);
    CHECK(result.output.find("Music integrity check PASSED") != std::string::npos);
}

TEST_CASE("check reports a database song whose file is missing")
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Check Song Missing", "SS");

    REQUIRE(fs::remove(song.path));

    const ProcessResult result = runCli({"check"});

    INFO("Output:\n" << result.output);
    CHECK(result.exitCode != 0);
    CHECK_FALSE(result.timedOut);
    CHECK(result.output.find("missing file: Check Song Missing.mp3") != std::string::npos);
}

TEST_CASE("check reports an untracked music file")
{
    TestEnvironment environment;
    createScannedSong(environment, "Check Known Song", "SS");

    const fs::path extra = environment.musicDir() / "A" / "Untracked Song.mp3";
    fs::create_directories(extra.parent_path());
    std::ofstream file(extra);
    REQUIRE(file.good());
    file.close();

    const ProcessResult result = runCli({"check"});

    INFO("Output:\n" << result.output);
    CHECK(result.exitCode != 0);
    CHECK_FALSE(result.timedOut);
    CHECK(result.output.find("not in DB: A/Untracked Song.mp3") != std::string::npos);
}

TEST_CASE("check reports a misplaced song")
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Check Misplaced Song", "SS");
    const fs::path misplaced = environment.musicDir() / "C" / song.path.filename();

    fs::create_directories(misplaced.parent_path());
    fs::rename(song.path, misplaced);

    const ProcessResult result = runCli({"check"});

    INFO("Output:\n" << result.output);
    CHECK(result.exitCode != 0);
    CHECK_FALSE(result.timedOut);
    CHECK(result.output.find("misplaced: Check Misplaced Song.mp3 is in C, DB rank is SS") != std::string::npos);
}

TEST_CASE("check reports duplicate filenames in different rank folders")
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Check Duplicate Song", "SS");
    const fs::path duplicate = environment.musicDir() / "A" / song.path.filename();

    fs::create_directories(duplicate.parent_path());
    fs::copy_file(song.path, duplicate);

    const ProcessResult result = runCli({"check"});

    INFO("Output:\n" << result.output);
    CHECK(result.exitCode != 0);
    CHECK_FALSE(result.timedOut);
    CHECK(result.output.find("duplicate filename: Check Duplicate Song.mp3") != std::string::npos);
}
