#include "../TestSupport.h"

TEST_CASE("Commands fail when database is unavailable" * doctest::test_suite("common"))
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

        const fs::path dbDirectory = environment.root() / "database";
        fs::create_directory(dbDirectory);
        environment.setDbPath(dbDirectory);

        const ProcessResult result = runCli(args);

        INFO("Command: " << args[0]);
        INFO("Exit code: " << result.exitCode);
        INFO("Output:\n" << result.output);

        CHECK(result.exitCode != 0);
        CHECK_FALSE(result.timedOut);
    }
}
