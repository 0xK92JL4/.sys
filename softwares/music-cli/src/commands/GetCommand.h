/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  GetCommand.h                                           ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:55:35 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/24 14:39:10 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include "commands/Command.h"
#include "core/Song.h"

class GetCommand : public Command
{
    private:
        static void printTable(const std::vector<Song> &songs);

    public:
        std::string name() const override;
        std::string syntax() const override;
        std::string description() const override;
        std::vector<std::string> flags() const override;
        int execute(Context &context, const Args &args) override;
};
