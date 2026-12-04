/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  PlaylistSync.cpp                                       ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:59:13 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 22:59:23 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "services/PlaylistSync.h"
#include "core/MusicError.h"

#include <filesystem>
#include <fstream>
#include <utility>

namespace fs = std::filesystem;

namespace
{
    struct Definition
    {
        std::string name;
        Rank rank;
        bool orBetter;
    };

    std::vector<Definition> definitions()
    {
        std::vector<Definition> result;

        for (Rank rank : Ranks::all())
        {
            result.push_back({Ranks::toString(rank), rank, false});
        }
        result.push_back({Ranks::toString(Rank::S) + "+", Rank::S, true});
        result.push_back({Ranks::toString(Rank::A) + "+", Rank::A, true});
        return result;
    }

    bool belongs(Rank songRank, const Definition &definition)
    {
        if (definition.orBetter)
        {
            return Ranks::isAtLeast(songRank, definition.rank);
        }
        return songRank == definition.rank;
    }
}

PlaylistSync::PlaylistSync(const SongRepository &songs, const Library &library, const std::string &directory)
    : _songs(songs)
    , _library(library)
    , _directory(directory)
{
}

void PlaylistSync::writePlaylist(const std::string &name, const std::vector<std::string> &paths) const
{
    fs::path target = fs::path(_directory) / name;
    fs::path temp = fs::path(_directory) / ("." + name + ".tmp");
    std::error_code error;

    {
        std::ofstream out(temp, std::ios::trunc);

        for (const std::string &path : paths)
        {
            out << path << '\n';
        }
        out.close();
        if (!out)
        {
            fs::remove(temp, error);
            throw MusicError("cannot write playlist '" + name + "' in " + _directory);
        }
    }

    fs::rename(temp, target, error);
    if (error)
    {
        std::error_code ignored;

        fs::remove(temp, ignored);
        throw MusicError("cannot replace playlist '" + name + "': " + error.message());
    }
}

SyncReport PlaylistSync::run() const
{
    SyncReport report;
    std::vector<std::pair<Rank, std::string>> files;
    std::error_code error;

    fs::create_directories(_directory, error);
    if (error)
    {
        throw MusicError("cannot create playlist directory '" + _directory + "': " + error.message());
    }

    for (const Song &song : _songs.all())
    {
        if (!_library.exists(song.rank, song.name))
        {
            report.warnings.push_back("skipped " + song.name + ": no file in " + Ranks::toString(song.rank) + "/");
            continue;
        }
        files.push_back({song.rank, fs::absolute(_library.path(song.rank, song.name)).string()});
    }

    for (const Definition &definition : definitions())
    {
        std::vector<std::string> paths;

        for (const auto &file : files)
        {
            if (belongs(file.first, definition))
            {
                paths.push_back(file.second);
            }
        }
        writePlaylist(definition.name, paths);
        report.playlists.push_back({definition.name, paths.size()});
    }

    fs::remove(fs::path(_directory) / "default", error);
    if (error)
    {
        throw MusicError("cannot delete the 'default' playlist: " + error.message());
    }
    return report;
}
