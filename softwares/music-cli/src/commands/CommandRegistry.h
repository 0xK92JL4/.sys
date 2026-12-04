/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  CommandRegistry.h                                      ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 10:35:05 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 10:46:28 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include "commands/Command.h"

#include <map>
#include <memory>
#include <string>

class CommandRegistry
{
    private:
        std::map<std::string, std::unique_ptr<Command>> _commands;

        void add(std::unique_ptr<Command> command);

    public:
        CommandRegistry();

        Command *find(const std::string &name) const;
        void printUsage() const;
};
