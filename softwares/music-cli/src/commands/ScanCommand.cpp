/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  ScanCommand.cpp                                        ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:57:30 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/25 15:19:36 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "commands/ScanCommand.h"
#include "commands/ReportPrinter.h"
#include "services/IntegrityChecker.h"
#include "ui/Output.h"
#include "ui/Prompt.h"

std::string ScanCommand::name() const
{
    return "scan";
}

std::string ScanCommand::syntax() const
{
    return "scan [--yes]";
}

std::string ScanCommand::description() const
{
    return "sync the database with the files on disk (--yes: add new songs, never delete)";
}

std::vector<std::string> ScanCommand::flags() const
{
    return {"--yes"};
}

void ScanCommand::printDiff(const ScanDiff &diff)
{
    if (!diff.added.empty())
    {
        Output::info("New songs (" + std::to_string(diff.added.size()) + "):");
        for (const LibraryEntry &entry : diff.added)
        {
            Output::info("  + " + Ranks::toString(entry.rank) + "/" + entry.name);
        }
    }
    if (!diff.removed.empty())
    {
        Output::info("Removed songs (" + std::to_string(diff.removed.size()) + "):");
        for (const Song &song : diff.removed)
        {
            std::string score = song.score ? std::to_string(*song.score) : "-";

            Output::info("  - " + song.name + " (id " + std::to_string(song.id)
                + ", rank " + Ranks::toString(song.rank) + ", score " + score + ")");
        }
    }
}

int ScanCommand::applyAdditionsOnly(Scanner &scanner, const ScanDiff &diff)
{
    ScanDiff additions;

    additions.added = diff.added;
    if (!additions.empty())
    {
        scanner.apply(additions);
        Output::ok(std::to_string(additions.added.size()) + " added");
    }
    if (!diff.removed.empty())
    {
        Output::warn(std::to_string(diff.removed.size())
            + " removed song(s) NOT applied: --yes never deletes, run 'music-cli scan' to review them");
    }
    return 0;
}

int ScanCommand::execute(Context &context, const Args &args)
{
    IntegrityChecker checker(context.songs(), context.library());
    Report report = checker.run(CheckMode::Scan);

    if (!report.ok())
    {
        ReportPrinter::print(report);
        Output::error("scan aborted: fix the problems above first");
        return 1;
    }
    ReportPrinter::printWarnings(report);

    Scanner scanner(context.database(), context.songs(), context.library());
    ScanDiff diff = scanner.diff();

    if (report.songCount == 0 && diff.added.empty())
    {
        Output::error("no music files found; check your music directory");
        return 1;
    }

    if (diff.empty())
    {
        Output::ok("library already up to date (" + std::to_string(report.songCount) + " songs)");
        return 0;
    }

    printDiff(diff);
    if (args.hasFlag("--yes"))
    {
        return applyAdditionsOnly(scanner, diff);
    }
    if (!Prompt::confirm("Apply? [y/N] "))
    {
        Output::info("aborted, nothing changed");
        return 1;
    }

    scanner.apply(diff);
    Output::ok(std::to_string(diff.added.size()) + " added, " + std::to_string(diff.removed.size()) + " removed");
    return 0;
}
