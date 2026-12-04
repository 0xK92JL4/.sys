/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Color.h                                                ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/22 13:48:49 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/23 11:44:02 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include <cstdio>
#include <string>

class Color
{
    private:
        Color() = delete;

    public:
        static bool enabled(std::FILE *stream);

        static std::string reset();
        static std::string bold();

        static std::string heat(int percent);

        static std::string paint(const std::string &text, const std::string &sequence, std::FILE *stream = stdout);

        static std::string gold();
        static std::string orange();
        static std::string yellow();
        static std::string silver();
        static std::string green();
        static std::string blue();
        static std::string purple();
        static std::string pink();
        static std::string red();
};
