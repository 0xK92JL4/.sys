/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Library.cpp                                            ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:53:39 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 22:54:16 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "library/Library.h"
#include "core/MusicError.h"

#include <algorithm>
#include <cctype>
#include <filesystem>

namespace fs = std::filesystem;

namespace
{
    bool isMp3(const fs::path &path)
    {
        std::string extension = path.extension().string();

        for (char &c : extension)
        {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
        return extension == ".mp3";
    }

    bool somethingAt(const std::string &path)
    {
        return fs::exists(fs::symlink_status(path));
    }
}

Library::Library(const std::string &root)
    : _root(root)
{
}

void Library::requireRoot() const
{
    if (!fs::is_directory(_root))
    {
        throw MusicError("music directory not found: " + _root + " (is it mounted?)");
    }
}

std::string Library::folderPath(Rank rank) const
{
    return _root + "/" + Ranks::toString(rank);
}

std::string Library::path(Rank rank, const std::string &name) const
{
    if (name.empty() || name == "." || name == ".." || name.find('/') != std::string::npos)
    {
        throw MusicError("invalid song name: '" + name + "'");
    }
    return folderPath(rank) + "/" + name;
}

bool Library::exists(Rank rank, const std::string &name) const
{
    return somethingAt(path(rank, name));
}

LibraryListing Library::list() const
{
    LibraryListing listing;

    requireRoot();
    try
    {
        for (Rank rank : Ranks::all())
        {
            std::string folder = folderPath(rank);

            if (!fs::is_directory(folder))
            {
                continue;
            }
            for (const fs::directory_entry &entry : fs::directory_iterator(folder))
            {
                std::string name = entry.path().filename().string();
                std::string shown = Ranks::toString(rank) + "/" + name;

                if (entry.is_directory())
                {
                    listing.warnings.push_back(shown + ": subfolder (not scanned)");
                }
                else if (!isMp3(entry.path()))
                {
                    listing.warnings.push_back(shown + ": not an mp3 file");
                }
                else if (!entry.is_regular_file())
                {
                    listing.warnings.push_back(shown + ": not a regular file");
                }
                else
                {
                    listing.songs.push_back({name, rank});
                }
            }
        }
    }
    catch (const fs::filesystem_error &error)
    {
        throw MusicError(std::string("cannot read music directory: ") + error.what());
    }

    std::sort(listing.songs.begin(), listing.songs.end(),
        [](const LibraryEntry &a, const LibraryEntry &b)
        {
            if (a.name != b.name)
            {
                return a.name < b.name;
            }
            return a.rank < b.rank;
        });
    std::sort(listing.warnings.begin(), listing.warnings.end());
    return listing;
}

void Library::move(const std::string &name, Rank from, Rank to)
{
    std::string source = path(from, name);
    std::string target = path(to, name);

    if (!somethingAt(source))
    {
        throw MusicError("file not found: " + source);
    }
    if (somethingAt(target))
    {
        throw MusicError("'" + name + "' already exists in " + Ranks::toString(to));
    }

    try
    {
        fs::create_directories(folderPath(to));
        fs::rename(source, target);
    }
    catch (const fs::filesystem_error &error)
    {
        throw MusicError("cannot move '" + name + "' to " + Ranks::toString(to) + ": " + error.code().message());
    }
}
