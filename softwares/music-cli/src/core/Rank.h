/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Rank.h                                                 ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:51:15 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 22:51:29 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include <array>
#include <string>

enum class Rank
{
    SS,
    S,
    A,
    B,
    C
};

namespace Ranks
{
    const std::array<Rank, 5> &all();
    Rank parse(const std::string &text);
    std::string toString(Rank rank);

    bool isAtLeast(Rank rank, Rank threshold);
}
