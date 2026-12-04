/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  config.h                                               ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 10:36:30 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/12/04 21:57:55 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

# define MUSIC_CLI_VERSION "0.1.0"

#include <cstdlib>
#include <sstream>
#include <string>
#include <vector>

namespace Config
{
    inline std::string envOrDefault(const char *name, const char *defaultValue)
    {
        const char *value = std::getenv(name);

        if (value == nullptr || value[0] == '\0')
            return defaultValue;
        return value;
    }

    inline std::string musicDir()
    {
        return envOrDefault("MUSIC_CLI_MUSIC_DIR", MUSIC_DIR);
    }

    inline std::string playlistsDir()
    {
        return envOrDefault("MUSIC_CLI_PLAYLISTS_DIR", PLAYLISTS_DIR);
    }

    inline std::string dbPath()
    {
        return envOrDefault("MUSIC_CLI_DB_PATH", DB_PATH);
    }

    inline std::string notify()
    {
        return envOrDefault("MUSIC_CLI_NOTIFY", NOTIFY);
    }

    inline std::vector<std::string> terminal()
    {
        std::string value = envOrDefault("MUSIC_CLI_TERMINAL", TERMINAL);

        std::istringstream stream(value);
        std::vector<std::string> command;
        std::string argument;

        while (stream >> argument)
            command.push_back(argument);

        return command;
    }
}
