#include "../../TestSupport.h"

TEST_CASE("organize dry-run reports a misplaced file without moving it")
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Organize Dry Run Song", "SS");
    const fs::path misplaced = environment.musicDir() / "C" / song.path.filename();

    fs::create_directories(misplaced.parent_path());
    fs::rename(song.path, misplaced);

    const ProcessResult result = runCli({"organize", "--dry-run"});

    INFO("Output:\n" << result.output);
    CHECK(result.exitCode == 0);
    CHECK_FALSE(result.timedOut);
    CHECK(result.output.find("would move Organize Dry Run Song.mp3: C -> SS")
        != std::string::npos);
    CHECK(result.output.find("dry run, nothing moved (1 to move)") != std::string::npos);
    CHECK(fs::exists(misplaced));
    CHECK_FALSE(fs::exists(song.path));
}

TEST_CASE("organize moves a misplaced file to its database rank")
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Organize Real Run Song", "SS");
    const fs::path misplaced = environment.musicDir() / "C" / song.path.filename();

    fs::create_directories(misplaced.parent_path());
    fs::rename(song.path, misplaced);

    const ProcessResult result = runCli({"organize"});

    INFO("Output:\n" << result.output);
    CHECK(result.exitCode == 0);
    CHECK_FALSE(result.timedOut);
    CHECK(fs::exists(song.path));
    CHECK_FALSE(fs::exists(misplaced));
}

TEST_CASE("organize skips duplicate filenames instead of moving either file")
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Organize Duplicate Song", "SS");
    const fs::path duplicate = environment.musicDir() / "C" / song.path.filename();

    fs::create_directories(duplicate.parent_path());
    fs::copy_file(song.path, duplicate);

    const ProcessResult result = runCli({"organize"});

    INFO("Output:\n" << result.output);
    CHECK(result.exitCode != 0);
    CHECK_FALSE(result.timedOut);
    CHECK(fs::exists(song.path));
    CHECK(fs::exists(duplicate));
    CHECK(result.output.find("duplicate filename: Organize Duplicate Song.mp3")
        != std::string::npos);
}
