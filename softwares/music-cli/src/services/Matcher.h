/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Matcher.h                                              ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:57:46 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/24 14:39:59 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include "core/Song.h"

#include <cstddef>
#include <string>
#include <vector>

class Matcher
{
    private:
        Matcher() = delete;

    public:
        static std::string title(const std::string &name);
        static std::vector<Song> find(const std::vector<Song> &songs, const std::string &query, std::size_t limit);

        static bool isClose(const Song &song, const std::string &query);
};
