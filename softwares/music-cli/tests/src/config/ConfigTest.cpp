#include "config/config.h"

#include <cstdlib>
#include <optional>
#include <string>
#include <doctest/doctest.h>

class ScopedEnv
{
    private:
        std::string _name;
        std::optional<std::string> _oldValue;

    public:
        ScopedEnv(const std::string &name, const std::optional<std::string> &value)
            : _name(name)
        {
            const char *oldValue = std::getenv(name.c_str());

            if (oldValue)
                _oldValue = oldValue;

            if (value)
                setenv(name.c_str(), value->c_str(), 1);
            else
                unsetenv(name.c_str());
        }

        ~ScopedEnv()
        {
            if (_oldValue)
                setenv(_name.c_str(), _oldValue->c_str(), 1);
            else
                unsetenv(_name.c_str());
        }
};

TEST_CASE("Config::envOrDefault")
{
    SUBCASE("returns the default when the variable is unset")
    {
        ScopedEnv variable("MUSIC_CLI_TEST_VALUE", std::nullopt);

        CHECK(Config::envOrDefault(
            "MUSIC_CLI_TEST_VALUE",
            "default"
        ) == "default");
    }

    SUBCASE("returns the environment variable when set")
    {
        ScopedEnv variable("MUSIC_CLI_TEST_VALUE", "custom");

        CHECK(Config::envOrDefault(
            "MUSIC_CLI_TEST_VALUE",
            "default"
        ) == "custom");

    }

    SUBCASE("returns the default when the variable is empty")
    {
        ScopedEnv variable("MUSIC_CLI_TEST_VALUE", "");

        CHECK(Config::envOrDefault(
            "MUSIC_CLI_TEST_VALUE",
            "default"
        ) == "default");

    }
}

TEST_CASE("Config::terminal")
{
    ScopedEnv terminal("MUSIC_CLI_TERMINAL", "st -e");

    const std::vector<std::string> command = Config::terminal();

    REQUIRE(command.size() == 2);
    CHECK(command[0] == "st");
    CHECK(command[1] == "-e");

}
