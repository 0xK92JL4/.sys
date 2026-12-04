/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Parse.cpp                                              ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:51:47 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/23 21:13:48 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "core/Parse.h"
#include "core/MusicError.h"

#include <charconv>
#include <system_error>

int Parse::integer(const std::string &text, const std::string &what)
{
    int value = 0;
    const char *end = text.data() + text.size();
    std::from_chars_result result = std::from_chars(text.data(), end, value);

    if (result.ec == std::errc::invalid_argument || result.ptr != end)
    {
        throw MusicError("invalid " + what + ": '" + text + "' (expected an integer)");
    }
    if (result.ec == std::errc::result_out_of_range)
    {
        throw MusicError(what + " out of range: '" + text + "'");
    }
    return value;
}
