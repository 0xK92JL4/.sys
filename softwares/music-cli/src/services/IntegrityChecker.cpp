/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  IntegrityChecker.cpp                                   ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:58:56 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 22:59:04 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "services/IntegrityChecker.h"

#include <algorithm>
#include <map>
#include <set>

namespace
{
    std::string joinRanks(const std::vector<Rank> &ranks)
    {
        std::string joined;

        for (Rank rank : ranks)
        {
            joined += (joined.empty() ? "" : ", ") + Ranks::toString(rank);
        }
        return joined;
    }
}

IntegrityChecker::IntegrityChecker(const SongRepository &songs, const Library &library)
    : _songs(songs)
    , _library(library)
{
}

Report IntegrityChecker::run(CheckMode mode) const
{
    Report report;
    LibraryListing listing = _library.list();
    std::vector<Song> songs = _songs.all();
    std::map<std::string, std::vector<Rank>> onDisk;
    std::set<std::string> known;

    report.songCount = songs.size();
    report.warnings = listing.warnings;

    for (const LibraryEntry &entry : listing.songs)
    {
        onDisk[entry.name].push_back(entry.rank);
    }
    for (const Song &song : songs)
    {
        known.insert(song.name);
    }

    for (const auto &found : onDisk)
    {
        if (found.second.size() > 1)
        {
            report.errors.push_back({IssueKind::Duplicate,
                "duplicate filename: " + found.first + " in " + joinRanks(found.second)});
        }
    }

    for (const Song &song : songs)
    {
        auto found = onDisk.find(song.name);

        if (found == onDisk.end())
        {
            if (mode == CheckMode::Full)
            {
                report.errors.push_back({IssueKind::Missing,
                    "missing file: " + song.name + " (DB rank: " + Ranks::toString(song.rank) + ")"});
            }
        }
        else if (found->second.size() == 1 && found->second[0] != song.rank)
        {
            report.errors.push_back({IssueKind::Misplaced,
                "misplaced: " + song.name + " is in " + Ranks::toString(found->second[0])
                + ", DB rank is " + Ranks::toString(song.rank)});
        }
    }

    if (mode == CheckMode::Full)
    {
        for (const LibraryEntry &entry : listing.songs)
        {
            if (known.count(entry.name) == 0)
            {
                report.errors.push_back({IssueKind::Untracked,
                    "not in DB: " + Ranks::toString(entry.rank) + "/" + entry.name});
            }
        }
    }

    std::stable_sort(report.errors.begin(), report.errors.end(),
        [](const Issue &a, const Issue &b)
        {
            return a.kind < b.kind;
        });
    return report;
}
