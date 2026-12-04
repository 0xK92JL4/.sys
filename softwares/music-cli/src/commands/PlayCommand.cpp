/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  PlayCommand.cpp                                        ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/22 13:53:23 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/22 13:53:28 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "commands/PlayCommand.h"

#include "core/MusicError.h"
#include "core/Parse.h"
#include "services/CmusClient.h"
#include "services/Matcher.h"
#include "ui/Output.h"

#include <algorithm>
#include <filesystem>
#include <optional>

namespace
{
    bool isNumber(const std::string &text)
    {
        return !text.empty() && std::all_of(text.begin(), text.end(),
            [](unsigned char c)
            {
                return c >= '0' && c <= '9';
            });
    }

    Song resolve(Context &context, const std::string &query)
    {
        if (isNumber(query))
        {
            int id = Parse::integer(query, "song id");
            std::optional<Song> song = context.songs().findById(id);

            if (!song)
            {
                throw MusicError("no song with id " + std::to_string(id));
            }
            return *song;
        }

        std::vector<Song> matches = Matcher::find(context.songs().all(), query, 1);

        if (matches.empty())
        {
            throw MusicError("no songs in the database (run 'music-cli scan')");
        }
        if (!Matcher::isClose(matches[0], query))
        {
            throw MusicError("no close match for '" + query + "' (closest: " + Matcher::title(matches[0].name)
                + ", id " + std::to_string(matches[0].id) + "; see 'music-cli get')");
        }
        return matches[0];
    }
}

std::string PlayCommand::name() const
{
    return "play";
}

std::string PlayCommand::syntax() const
{
    return "play <id|query>";
}

std::string PlayCommand::description() const
{
    return "play a song in cmus, by id or by the closest title";
}

std::vector<std::string> PlayCommand::flags() const
{
    return {};
}

int PlayCommand::execute(Context &context, const Args &args)
{
    std::string query;

    for (std::size_t i = 0; i < args.positionalCount(); ++i)
    {
        query += (i == 0 ? "" : " ") + args.positional(i);
    }
    if (query.empty())
    {
        throw MusicError("usage: " + syntax());
    }

    Song song = resolve(context, query);

    if (!context.library().exists(song.rank, song.name))
    {
        throw MusicError("'" + song.name + "' has no file in " + Ranks::toString(song.rank)
            + "/ (run 'music-cli check')");
    }

    CmusClient::play(std::filesystem::absolute(context.library().path(song.rank, song.name)).string());
    Output::ok("playing: " + Matcher::title(song.name) + " (" + Ranks::toString(song.rank) + ", "
        + (song.score ? std::to_string(*song.score) : "-") + ")");
    return 0;
}
