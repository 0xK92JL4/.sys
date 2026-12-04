/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  RunCommand.cpp                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:57:01 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/24 17:33:33 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "commands/RunCommand.h"
#include "commands/ReportPrinter.h"
#include "config/config.h"
#include "services/CmusClient.h"
#include "services/IntegrityChecker.h"
#include "services/PlaylistSync.h"
#include "ui/Output.h"

std::string RunCommand::name() const
{
    return "run";
}

std::string RunCommand::syntax() const
{
    return "run [--new-window]";
}

std::string RunCommand::description() const
{
    return "check the library, sync the playlists, then start cmus (--new-window: in a new terminal window)";
}

std::vector<std::string> RunCommand::flags() const
{
    return {"--new-window"};
}

int RunCommand::execute(Context &context, const Args &args)
{
    if (CmusClient::isRunning())
    {
        Output::error("cmus is already running: close it first");
        return 1;
    }

    IntegrityChecker checker(context.songs(), context.library());
    Report report = checker.run(CheckMode::Full);

    if (!report.ok())
    {
        ReportPrinter::print(report);
        Output::error("not starting cmus: fix the problems above first");
        return 1;
    }
    ReportPrinter::printWarnings(report);

    PlaylistSync playlists(context.songs(), context.library(), context.playlistsDir());

    playlists.run();

    std::vector<std::string> command;

    if (args.hasFlag("--new-window"))
    {
        command = Config::terminal();
    }
    command.push_back("cmus");

    context.database().close();
    Output::flushNotification();
    CmusClient::launch(command);
    return 1;
}
