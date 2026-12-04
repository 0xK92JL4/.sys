/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  PlaylistSync.h                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:59:53 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 23:00:04 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include "db/SongRepository.h"
#include "library/Library.h"

#include <cstddef>
#include <string>
#include <vector>

struct PlaylistInfo
{
    std::string name;
    std::size_t count;
};

struct SyncReport
{
    std::vector<PlaylistInfo> playlists;
    std::vector<std::string> warnings;
};

class PlaylistSync
{
    private:
        const SongRepository &_songs;
        const Library &_library;
        std::string _directory;

        void writePlaylist(const std::string &name, const std::vector<std::string> &paths) const;

    public:
        PlaylistSync(const SongRepository &songs, const Library &library, const std::string &directory);

        SyncReport run() const;
};
