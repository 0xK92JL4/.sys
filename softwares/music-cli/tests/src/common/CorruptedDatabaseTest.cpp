#include "../TestSupport.h"

#include <fstream>

TEST_CASE("Commands fail when the database is corrupted" * doctest::test_suite("common"))
{
    TestEnvironment environment;

    const fs::path corruptedDb = environment.root() / "corrupted.db";

    {
        std::ofstream file(corruptedDb, std::ios::binary);
        REQUIRE(file.is_open());

        const char invalidData[] = {
            '\x13', '\x37', '\x42', '\x00',
            '\xFF', '\xA5', '\x7E', '\x19'
        };

        file.write(invalidData, sizeof(invalidData));
        REQUIRE(file.good());
    }

    environment.setDbPath(corruptedDb);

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

    for (const auto &command : commands)
    {
        const ProcessResult result = runCli(command);

        INFO("Command: " << command[0]);
        INFO("Exit code: " << result.exitCode);
        INFO("Output:\n" << result.output);

        CHECK(result.exitCode != 0);
        CHECK_FALSE(result.timedOut);
    }
}
