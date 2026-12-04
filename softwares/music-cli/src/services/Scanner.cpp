/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Scanner.cpp                                            ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 23:01:27 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 23:01:34 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "services/Scanner.h"
#include "db/Transaction.h"

#include <set>

Scanner::Scanner(Database &db, SongRepository &songs, const Library &library)
    : _db(db)
    , _songs(songs)
    , _library(library)
{
}

ScanDiff Scanner::diff() const
{
    ScanDiff result;
    LibraryListing listing = _library.list();
    std::set<std::string> onDisk;
    std::set<std::string> known;

    for (const LibraryEntry &entry : listing.songs)
    {
        onDisk.insert(entry.name);
    }
    for (const Song &song : _songs.all())
    {
        known.insert(song.name);
        if (onDisk.count(song.name) == 0)
        {
            result.removed.push_back(song);
        }
    }
    for (const LibraryEntry &entry : listing.songs)
    {
        if (known.count(entry.name) == 0)
        {
            result.added.push_back(entry);
        }
    }
    return result;
}

void Scanner::apply(const ScanDiff &diff)
{
    Transaction transaction(_db);

    for (const Song &song : diff.removed)
    {
        _songs.remove(song.id);
    }
    for (const LibraryEntry &entry : diff.added)
    {
        _songs.insert(entry.name, entry.rank);
    }
    transaction.commit();
}
