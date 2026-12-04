#include "../TestSupport.h"
#include "../SongFactory.h"

#include <sqlite3.h>

static void checkQuietSuccess(const ProcessResult &result)
{
    CHECK(result.exitCode == 0);
    CHECK_FALSE(result.timedOut);
    CHECK_MESSAGE(result.output.empty(), result.output);
}

static void checkQuietFailure(const ProcessResult &result)
{
    CHECK(result.exitCode != 0);
    CHECK_FALSE(result.timedOut);
    CHECK_MESSAGE(!result.output.empty(), "Expected an error message");
}

static void createEmptyDatabase(const fs::path &path)
{
    sqlite3 *db = nullptr;

    if (sqlite3_open(path.c_str(), &db) != SQLITE_OK)
    {
        const std::string error =
            db ? sqlite3_errmsg(db) : "unknown error";

        if (db)
            sqlite3_close(db);

        throw std::runtime_error("Cannot create test database: " + error);
    }

    sqlite3_close(db);
}

static void prepareMusicLibrary(TestEnvironment &environment)
{
    createEmptyDatabase(environment.dbPath());

    SongFactory::createSongs(environment.musicDir(), 10);

    INFO("Music directory: " << environment.musicDir());

    const ProcessResult result = runCli({"scan", "--yes"});

    INFO("Failed to prepare music library:\n" << result.output);
    REQUIRE(result.exitCode == 0);
}

TEST_SUITE("common")
{
    TEST_CASE("--quiet preserves errors")
    {
        const std::vector<std::vector<std::string>> commands = {
            {"check"},
            {"get", "test"},
            {"organize"},
            {"play", "1"},
            {"playlist-sync"},
            {"rank", "1", "A"},
            {"rate", "1", "5"},
            {"run"},
            {"scan"}
        };

        for (const auto &args : commands)
        {
            TestEnvironment environment;

            const fs::path dbDirectory =
                environment.root() / "database";

            fs::create_directory(dbDirectory);
            environment.setDbPath(dbDirectory);

            std::vector<std::string> quietArgs = args;
            quietArgs.push_back("--quiet");

            const ProcessResult result = runCli(quietArgs);

            INFO("Command: " << args[0]);
            INFO("Output: " << result.output);

            checkQuietFailure(result);
        }
    }

    TEST_CASE("--quiet suppresses successful command output")
    {
        TestEnvironment environment;

        prepareMusicLibrary(environment);

        const std::vector<std::vector<std::string>> commands = {
            {"check", "--quiet"},
            {"get", "1", "--quiet"},
            {"organize", "--quiet"},
            {"playlist-sync", "--quiet"},
            {"rank", "1", "A", "--quiet"},
            {"rate", "1", "5", "--quiet"},
            {"scan", "--quiet"}
        };

        for (const auto &args : commands)
        {
            const ProcessResult result = runCli(args);

            INFO("Command: " << args[0]);
            INFO("Output: " << result.output);

            checkQuietSuccess(result);
        }
    }
}
