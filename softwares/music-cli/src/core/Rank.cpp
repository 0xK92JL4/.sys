/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Rank.cpp                                               ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:51:57 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 22:53:16 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "core/Rank.h"
#include "core/MusicError.h"

#include <cctype>

namespace
{
    static const std::array<Rank, 5> ALL = {Rank::SS, Rank::S, Rank::A, Rank::B, Rank::C};
    static const char *const NAMES[] = {"SS", "S", "A", "B", "C"};
}

const std::array<Rank, 5> &Ranks::all()
{
    return ALL;
}

std::string Ranks::toString(Rank rank)
{
    return NAMES[static_cast<int>(rank)];
}

Rank Ranks::parse(const std::string &text)
{
    std::string upper = text;

    for (char &c : upper)
    {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }

    for (Rank rank : ALL)
    {
        if (upper == toString(rank))
        {
            return rank;
        }
    }

    std::string expected;
    for (Rank rank : ALL)
    {
        expected += (expected.empty() ? "" : ", ") + toString(rank);
    }
    throw MusicError("invalid rank '" + text + "' (expected " + expected + ")");
}

bool Ranks::isAtLeast(Rank rank, Rank threshold)
{
    return static_cast<int>(rank) <= static_cast<int>(threshold);
}
