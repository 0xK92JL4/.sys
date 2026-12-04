/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  CommandFormatter.cpp                                   ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/23 10:51:17 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/23 11:06:42 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "commands/Command.h"
#include "ui/CommandFormatter.h"
#include "ui/Color.h"

std::string CommandFormatter::syntax(const Command &command)
{
    std::string syntax = command.syntax();
    std::string name = command.name();

    if (syntax.compare(0, name.size(), name) != 0
        || (syntax.size() > name.size() && syntax[name.size()] != ' '))
    {
        return Color::paint(syntax, Color::orange());
    }

    return Color::paint(name, Color::bold() + Color::blue())
        + Color::paint(syntax.substr(name.size()), Color::orange());
}

std::string CommandFormatter::description(const Command &command)
{
    return Color::paint(command.description(), Color::silver());
}
