/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  PlaylistSyncCommand.cpp                                ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:57:17 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/23 10:27:56 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "commands/PlaylistSyncCommand.h"

#include "commands/ReportPrinter.h"
#include "services/CmusClient.h"
#include "services/PlaylistSync.h"
#include "ui/Output.h"

std::string PlaylistSyncCommand::name() const
{
    return "playlist-sync";
}

std::string PlaylistSyncCommand::syntax() const
{
    return "playlist-sync";
}

std::string PlaylistSyncCommand::description() const
{
    return "rewrite the cmus playlists (SS, S, A, B, C, S+, A+) from the database (run does this before starting cmus)";
}

std::vector<std::string> PlaylistSyncCommand::flags() const
{
    return {};
}

int PlaylistSyncCommand::execute(Context &context, const Args &)
{
    PlaylistSync playlists(context.songs(), context.library(), context.playlistsDir());
    SyncReport report = playlists.run();
    std::string summary;

    for (const PlaylistInfo &playlist : report.playlists)
    {
        summary += (summary.empty() ? "" : ", ") + playlist.name + " " + std::to_string(playlist.count);
    }
    ReportPrinter::printWarnings(report.warnings);
    Output::ok("playlists synced: " + summary);

    if (CmusClient::isRunning())
    {
        Output::warn("cmus is running: it overwrites these playlists when it exits, run 'music-cli run' to start it with fresh ones");
    }
    return 0;
}
