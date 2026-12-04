/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Args.h                                                 ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 10:31:04 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 10:43:42 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include <cstddef>
#include <set>
#include <string>
#include <vector>

class Args
{
    private:
        std::string _command;
        std::vector<std::string> _positionals;
        std::set<std::string> _flags;

        static bool isFlag(const std::string &token);

    public:
        Args(int argc, char **argv);

        const std::string &command() const;
        const std::string &positional(std::size_t index) const;
        std::size_t positionalCount() const;
        bool hasFlag(const std::string &flag) const;
        const std::set<std::string> &flags() const;
};
