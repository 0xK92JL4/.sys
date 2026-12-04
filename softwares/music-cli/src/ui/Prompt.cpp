/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Prompt.cpp                                             ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 23:03:00 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 23:03:02 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "ui/Prompt.h"

#include <cctype>
#include <cstdio>
#include <iostream>

bool Prompt::confirm(const std::string &question)
{
    std::string answer;

    std::fputs(question.c_str(), stdout);
    std::fflush(stdout);
    if (!std::getline(std::cin, answer))
    {
        std::fputs("\n", stdout);
        return false;
    }

    for (char &c : answer)
    {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return answer == "y" || answer == "yes";
}
