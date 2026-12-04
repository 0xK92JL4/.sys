/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Context.h                                              ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 10:33:30 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 10:44:51 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include "db/Database.h"
#include "db/SongRepository.h"
#include "library/Library.h"

#include <string>

class Context
{
    private:
        std::string _musicDir;
        std::string _playlistsDir;
        std::string _dbPath;
        Database _database;
        SongRepository _songs;
        Library _library;

        static std::string expandHome(const std::string &path);

    public:
        Context();

        const std::string &musicDir() const;
        const std::string &playlistsDir() const;
        const std::string &dbPath() const;
        Database &database();
        SongRepository &songs();
        Library &library();
};
