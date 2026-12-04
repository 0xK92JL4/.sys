/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Color.cpp                                              ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/23 11:33:35 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/23 11:43:36 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "ui/Color.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <unistd.h>

namespace
{
    // xterm-256 colors from red through yellow to green.
    static const int HEAT_PALETTE[] = {196, 202, 208, 214, 220, 226, 190, 154, 118, 82, 46};

    bool noColorRequested()
    {
        const char *value = std::getenv("NO_COLOR");

        return value != nullptr && *value != '\0';
    }

    bool supports256Colors()
    {
        const char *term = std::getenv("TERM");

        return std::getenv("COLORTERM") != nullptr || (term != nullptr && std::strstr(term, "256color") != nullptr);
    }
}

bool Color::enabled(std::FILE *stream)
{
    return isatty(fileno(stream)) != 0 && !noColorRequested();
}

std::string Color::reset()
{
    return "\033[0m";
}

std::string Color::bold()
{
    return "\033[1m";
}

std::string Color::heat(int percent)
{
    int clamped = std::max(0, std::min(100, percent));
    int steps = static_cast<int>(std::size(HEAT_PALETTE));

    if (supports256Colors())
    {
        return "\033[38;5;" + std::to_string(HEAT_PALETTE[clamped * (steps - 1) / 100]) + "m";
    }
    if (clamped < 34)
    {
        return "\033[31m";
    }
    return clamped < 67 ? "\033[33m" : "\033[32m";
}

std::string Color::paint(const std::string &text, const std::string &sequence, std::FILE *stream)
{
    if (sequence.empty() || !enabled(stream))
        return text;

    return sequence + text + reset();
}

std::string Color::gold()
{
    return supports256Colors() ? "\033[38;5;220m" : "\033[33m";
}

std::string Color::orange()
{
    return supports256Colors() ? "\033[38;5;214m" : "\033[33m";
}

std::string Color::yellow()
{
    return supports256Colors() ? "\033[38;5;226m" : "\033[33m";
}

std::string Color::silver()
{
    return supports256Colors() ? "\033[38;5;250m" : "\033[37m";
}

std::string Color::green()
{
    return supports256Colors() ? "\033[38;5;46m" : "\033[32m";
}

std::string Color::blue()
{
    return supports256Colors() ? "\033[38;5;39m" : "\033[34m";
}

std::string Color::purple()
{
    return supports256Colors() ? "\033[38;5;135m" : "\033[35m";
}

std::string Color::pink()
{
    return supports256Colors() ? "\033[38;5;213m" : "\033[35m";
}

std::string Color::red()
{
    return supports256Colors() ? "\033[38;5;196m" : "\033[31m";
}
