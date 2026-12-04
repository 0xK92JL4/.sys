
#include "../TestSupport.h"

#include <sqlite3.h>

static void createEmptyDatabase(const fs::path &path)
{
    sqlite3 *db = nullptr;

    if (sqlite3_open(path.c_str(), &db) != SQLITE_OK)
    {
        const std::string error = db ? sqlite3_errmsg(db) : "unknown error";

        if (db)
            sqlite3_close(db);

        throw std::runtime_error("Cannot create test database: " + error);
    }

    sqlite3_close(db);
}

TEST_CASE("Commands reject a database with no songs" * doctest::test_suite("common"))
{
    const std::vector<std::vector<std::string>> commands = {
        {"check"},
        {"get", "test"},
        {"organize"},
        {"play", "1"},
        {"playlist-sync"},
        {"rank", "1", "A"},
        {"rate", "1", "5"},
        {"run", "--new-window"},
        {"scan"}
    };

    for (const auto &args : commands)
    {
        TestEnvironment environment;

        createEmptyDatabase(environment.dbPath());

        const ProcessResult result = runCli(args);

        INFO("Command: " << args[0]);
        INFO("Exit code: " << result.exitCode);
        INFO("Output:\n" << result.output);

        CHECK(result.exitCode != 0);
        CHECK_FALSE(result.timedOut);
        CHECK(result.exitCode != 0);
        CHECK(result.exitCode != 134);
        CHECK(result.exitCode != 139);
    }
}
