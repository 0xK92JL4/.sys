/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  SongTarget.cpp                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:55:48 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 22:56:00 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "commands/SongTarget.h"
#include "core/MusicError.h"
#include "core/Parse.h"
#include "services/CmusClient.h"

#include <filesystem>
#include <optional>

SongTarget::SongTarget(const Song &song, std::size_t valueIndex, const std::string &usage)
    : _song(song)
    , _valueIndex(valueIndex)
    , _usage(usage)
{
}

Song SongTarget::current(Context &context)
{
    std::string name = std::filesystem::path(CmusClient::currentFile()).filename().string();
    std::optional<Song> song = context.songs().findByName(name);

    if (!song)
    {
        throw MusicError("'" + name + "' is playing but is not in the database (run 'music-cli scan')");
    }
    return *song;
}

SongTarget SongTarget::resolve(Context &context, const Args &args, const std::string &usage)
{
    if (args.hasFlag("--current"))
    {
        return SongTarget(current(context), 0, usage);
    }

    if (args.positionalCount() == 0)
    {
        throw MusicError("usage: " + usage);
    }

    int id = Parse::integer(args.positional(0), "song id");
    std::optional<Song> song = context.songs().findById(id);

    if (!song)
    {
        throw MusicError("no song with id " + std::to_string(id));
    }
    return SongTarget(*song, 1, usage);
}

const Song &SongTarget::song() const
{
    return _song;
}

const std::string &SongTarget::value(const Args &args) const
{
    if (args.positionalCount() != _valueIndex + 1)
    {
        throw MusicError("usage: " + _usage);
    }
    return args.positional(_valueIndex);
}
