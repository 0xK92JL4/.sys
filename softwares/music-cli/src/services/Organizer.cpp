/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Organizer.cpp                                          ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:58:17 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 22:58:24 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "services/Organizer.h"
#include "core/MusicError.h"

#include <map>

Organizer::Organizer(Library &library, const SongRepository &songs)
    : _library(library)
    , _songs(songs)
{
}

OrganizePlan Organizer::plan() const
{
    OrganizePlan result;
    std::map<std::string, std::vector<Rank>> onDisk;

    for (const LibraryEntry &entry : _library.list().songs)
    {
        onDisk[entry.name].push_back(entry.rank);
    }

    for (const Song &song : _songs.all())
    {
        auto found = onDisk.find(song.name);

        if (found == onDisk.end())
        {
            continue;
        }
        if (found->second.size() > 1)
        {
            std::string folders;

            for (Rank rank : found->second)
            {
                folders += (folders.empty() ? "" : ", ") + Ranks::toString(rank);
            }
            result.skipped.push_back("duplicate filename: " + song.name + " in " + folders + " (fix by hand)");
        }
        else if (found->second[0] != song.rank)
        {
            result.moves.push_back({song.name, found->second[0], song.rank});
        }
    }
    return result;
}

OrganizeResult Organizer::apply(const OrganizePlan &plan)
{
    OrganizeResult result;

    for (const OrganizeMove &move : plan.moves)
    {
        try
        {
            _library.move(move.name, move.from, move.to);
            result.moved.push_back(move);
        }
        catch (const MusicError &error)
        {
            result.failed.push_back(error.what());
        }
    }
    return result;
}
