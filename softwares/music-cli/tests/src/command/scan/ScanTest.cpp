#include "../../TestSupport.h"

#include <fstream>

TEST_CASE("scan --yes adds a new song to the database")
{
    TestEnvironment environment;
    createTestDatabase(environment.dbPath());

    const fs::path path = environment.musicDir() / "A" / "Scan Added Song.mp3";
    fs::create_directories(path.parent_path());
    std::ofstream file(path);
    REQUIRE(file.good());
    file.close();

    const ProcessResult scan = runCli({"scan", "--yes"});

    INFO("Output:\n" << scan.output);
    REQUIRE(scan.exitCode == 0);
    REQUIRE_FALSE(scan.timedOut);
    CHECK(scan.output.find("1 added") != std::string::npos);

    const ProcessResult get = runCli({"get", "Scan Added Song", "--name-only"});
    CHECK(get.exitCode == 0);
    CHECK_FALSE(get.timedOut);
    CHECK(get.output == "Scan Added Song\n");
}

TEST_CASE("scan --yes adds new songs but never deletes missing database entries")
{
    TestEnvironment environment;
    const TestSong existing = createScannedSong(
        environment, "Scan Existing Database Song", "A");
    REQUIRE(fs::remove(existing.path));

    const fs::path added = environment.musicDir() / "B" / "Scan Additional Song.mp3";
    fs::create_directories(added.parent_path());
    std::ofstream file(added);
    REQUIRE(file.good());
    file.close();

    const ProcessResult scan = runCli({"scan", "--yes"});

    INFO("Output:\n" << scan.output);
    CHECK(scan.exitCode == 0);
    CHECK_FALSE(scan.timedOut);
    CHECK(scan.output.find("1 added") != std::string::npos);
    CHECK(scan.output.find("1 removed song(s) NOT applied") != std::string::npos);

    const ProcessResult oldSong = runCli({"get", existing.title, "--id-only"});
    CHECK(oldSong.exitCode == 0);
    CHECK_FALSE(oldSong.timedOut);
    CHECK(parseFirstInteger(oldSong.output) == existing.id);

    const ProcessResult newSong = runCli({"get", "Scan Additional Song", "--name-only"});
    CHECK(newSong.exitCode == 0);
    CHECK_FALSE(newSong.timedOut);
    CHECK(newSong.output == "Scan Additional Song\n");
}
