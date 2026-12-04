/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Command.h                                              ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 10:34:19 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 22:55:11 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include "app/Args.h"
#include "app/Context.h"

#include <string>
#include <vector>

class Command
{
    public:
        virtual ~Command() = default;

        virtual std::string name() const = 0;
        virtual std::string syntax() const = 0;
        virtual std::string description() const = 0;
        virtual std::vector<std::string> flags() const = 0;
        virtual int execute(Context &context, const Args &args) = 0;

        bool accepts(const std::string &flag) const;
};
