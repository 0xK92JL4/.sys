/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Args.cpp                                               ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 10:33:11 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 22:53:26 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "app/Args.h"
#include "core/MusicError.h"

bool Args::isFlag(const std::string &token)
{
    return token.size() > 2 && token.compare(0, 2, "--") == 0;
}

Args::Args(int argc, char **argv)
{
    int first = 1;

    if (argc > 1 && !isFlag(argv[1]))
    {
        _command = argv[1];
        first = 2;
    }

    for (int i = first; i < argc; ++i)
    {
        std::string token = argv[i];

        if (isFlag(token))
        {
            _flags.insert(token);
        }
        else
        {
            _positionals.push_back(token);
        }
    }
}

const std::string &Args::command() const
{
    return _command;
}

const std::string &Args::positional(std::size_t index) const
{
    if (index >= _positionals.size())
    {
        throw MusicError("missing argument #" + std::to_string(index + 1));
    }
    return _positionals[index];
}

std::size_t Args::positionalCount() const
{
    return _positionals.size();
}

bool Args::hasFlag(const std::string &flag) const
{
    return _flags.count(flag) > 0;
}

const std::set<std::string> &Args::flags() const
{
    return _flags;
}
