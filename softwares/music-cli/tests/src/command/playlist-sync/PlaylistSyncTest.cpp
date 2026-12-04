#include "../../TestSupport.h"

#include <fstream>
#include <iterator>

static std::vector<std::string> readLines(const fs::path &path)
{
    std::ifstream file(path);
    if (!file)
        throw std::runtime_error("Cannot open playlist: " + path.string());

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line))
        lines.push_back(line);
    return lines;
}

TEST_CASE("playlist-sync writes all seven playlists with the correct rank membership")
{
    TestEnvironment environment;
    const TestSong ss = createScannedSong(environment, "Playlist SS Song", "SS");
    const TestSong s = createScannedSong(environment, "Playlist S Song", "S");
    const TestSong a = createScannedSong(environment, "Playlist A Song", "A");
    const TestSong b = createScannedSong(environment, "Playlist B Song", "B");
    const TestSong c = createScannedSong(environment, "Playlist C Song", "C");

    const fs::path staleDefault = environment.playlistsDir() / "default";
    {
        std::ofstream file(staleDefault);
        REQUIRE(file.good());
        file << "stale playlist\n";
    }

    const ProcessResult result = runCli({"playlist-sync"});

    INFO("Output:\n" << result.output);
    REQUIRE(result.exitCode == 0);
    REQUIRE_FALSE(result.timedOut);

    CHECK(readLines(environment.playlistsDir() / "SS")
        == std::vector<std::string>{fs::absolute(ss.path).string()});
    CHECK(readLines(environment.playlistsDir() / "S")
        == std::vector<std::string>{fs::absolute(s.path).string()});
    CHECK(readLines(environment.playlistsDir() / "A")
        == std::vector<std::string>{fs::absolute(a.path).string()});
    CHECK(readLines(environment.playlistsDir() / "B")
        == std::vector<std::string>{fs::absolute(b.path).string()});
    CHECK(readLines(environment.playlistsDir() / "C")
        == std::vector<std::string>{fs::absolute(c.path).string()});
    CHECK(readLines(environment.playlistsDir() / "S+")
        == std::vector<std::string>{
            fs::absolute(ss.path).string(), fs::absolute(s.path).string()
        });
    CHECK(readLines(environment.playlistsDir() / "A+")
        == std::vector<std::string>{
            fs::absolute(ss.path).string(),
            fs::absolute(s.path).string(),
            fs::absolute(a.path).string()
        });

    CHECK_FALSE(fs::exists(staleDefault));
    CHECK(std::distance(
        fs::directory_iterator(environment.playlistsDir()),
        fs::directory_iterator()) == 7);
}

TEST_CASE("playlist-sync succeeds with missing song files and reports them as skipped")
{
    TestEnvironment environment;
    const TestSong song = createScannedSong(
        environment, "Playlist Missing File Song", "SS");
    REQUIRE(fs::remove(song.path));

    const ProcessResult result = runCli({"playlist-sync"});

    INFO("Output:\n" << result.output);
    CHECK(result.exitCode == 0);
    CHECK_FALSE(result.timedOut);
    CHECK(result.output.find("skipped Playlist Missing File Song.mp3: no file in SS/")
        != std::string::npos);
    CHECK(readLines(environment.playlistsDir() / "SS").empty());
}
