/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Scanner.h                                              ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:59:25 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/23 21:14:16 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include "db/Database.h"
#include "db/SongRepository.h"
#include "library/Library.h"

#include <vector>

struct ScanDiff
{
    std::vector<LibraryEntry> added;
    std::vector<Song> removed;

    bool empty() const
    {
        return added.empty() && removed.empty();
    }
};

class Scanner
{
    private:
        Database &_db;
        SongRepository &_songs;
        const Library &_library;

    public:
        Scanner(Database &db, SongRepository &songs, const Library &library);

        ScanDiff diff() const;
        void apply(const ScanDiff &diff);
};
