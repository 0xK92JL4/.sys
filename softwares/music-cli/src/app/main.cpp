/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  main.cpp                                               ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/19 11:31:37 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/12/04 22:09:00 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "app/Args.h"
#include "app/Context.h"
#include "commands/CommandRegistry.h"
#include "config/version.h"
#include "core/MusicError.h"
#include "ui/Output.h"
#include "ui/Text.h"

#include <set>

static const std::set<std::string> GLOBAL_FLAGS = {"--quiet", "--notify", "--help", "--version" };

int main(int argc, char **argv)
{
    try
    {
        Args args(argc, argv);

        if (args.hasFlag("--version"))
        {
            Output::info("music-cli " + std::string(Config::VERSION));
            return 0;
        }

        CommandRegistry registry;

        Output::setQuiet(args.hasFlag("--quiet"));
        Output::setNotify(args.hasFlag("--notify"),
            "music-cli" + (args.command().empty() ? "" : " " + args.command()));

        if (args.command().empty())
        {
            registry.printUsage();
            return args.hasFlag("--help") ? 0 : 1;
        }

        Command *command = registry.find(args.command());
        if (command == nullptr)
        {
            Output::error("unknown command: " + args.command());
            registry.printUsage();
            return 1;
        }

        for (const std::string &flag : args.flags())
        {
            if (GLOBAL_FLAGS.count(flag) == 0 && !command->accepts(flag))
            {
                throw MusicError("unknown option for '" + command->name() + "': " + flag);
            }
        }

        Context context;
        if (args.command() != "scan" && context.songs().all().empty())
        {
            Output::error("library is empty; run 'music-cli scan' first");
            return 1;
        }

        return command->execute(context, args);
    }
    catch (const MusicError &error)
    {
        Output::error(error.what());
        return 1;
    }
}
