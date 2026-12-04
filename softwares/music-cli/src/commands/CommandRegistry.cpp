/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  CommandRegistry.cpp                                    ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 10:35:20 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/23 11:16:13 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "commands/CommandRegistry.h"
#include "commands/CheckCommand.h"
#include "commands/GetCommand.h"
#include "commands/OrganizeCommand.h"
#include "commands/PlayCommand.h"
#include "commands/PlaylistSyncCommand.h"
#include "commands/RankCommand.h"
#include "commands/RateCommand.h"
#include "commands/RunCommand.h"
#include "commands/ScanCommand.h"
#include "ui/CommandFormatter.h"
#include "ui/Output.h"
#include "ui/Color.h"
#include "ui/Text.h"

#include <algorithm>

CommandRegistry::CommandRegistry()
{
    add(std::make_unique<CheckCommand>());
    add(std::make_unique<ScanCommand>());
    add(std::make_unique<GetCommand>());
    add(std::make_unique<RankCommand>());
    add(std::make_unique<RateCommand>());
    add(std::make_unique<PlaylistSyncCommand>());
    add(std::make_unique<OrganizeCommand>());
    add(std::make_unique<RunCommand>());
    add(std::make_unique<PlayCommand>());
}

void CommandRegistry::add(std::unique_ptr<Command> command)
{
    std::string name = command->name();
    _commands[name] = std::move(command);
}

Command *CommandRegistry::find(const std::string &name) const
{
    auto it = _commands.find(name);

    if (it == _commands.end())
    {
        return nullptr;
    }
    return it->second.get();
}

void CommandRegistry::printUsage() const
{
    if (Output::notifying())
    {
        return;
    }
    Output::info(Color::paint("usage: music-cli <command> [args] [--quiet] [--notify]", Color::pink()));
    Output::info("");
    std::size_t width = 0;

    for (const auto &entry : _commands)
    {
        width = std::max(width, entry.second->syntax().size());
    }
    for (const auto &entry : _commands)
    {
        const Command &command = *entry.second;
        std::string syntax = command.syntax();

        std::string formattedSyntax = CommandFormatter::syntax(command);
        std::string formattedDescription = CommandFormatter::description(command);

        std::string padding(width - Text::width(syntax), ' ');

        Output::info("  " + formattedSyntax + padding + "   " + formattedDescription);
    }
}
