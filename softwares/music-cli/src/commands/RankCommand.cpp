/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  RankCommand.cpp                                        ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:57:24 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/23 10:36:34 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "commands/RankCommand.h"
#include "commands/SongTarget.h"
#include "services/Ranker.h"
#include "ui/Output.h"

std::string RankCommand::name() const
{
    return "rank";
}

std::string RankCommand::syntax() const
{
    return "rank <id|--current> <SS|S|A|B|C>";
}

std::string RankCommand::description() const
{
    return "change a song's rank and move its file";
}

std::vector<std::string> RankCommand::flags() const
{
    return {"--current"};
}

int RankCommand::execute(Context &context, const Args &args)
{
    SongTarget target = SongTarget::resolve(context, args, syntax());
    Rank rank = Ranks::parse(target.value(args));
    const Song &song = target.song();

    if (song.rank == rank)
    {
        Output::info(song.name + " is already rank " + Ranks::toString(rank));
        return 0;
    }

    Ranker ranker(context.library(), context.songs());

    ranker.setRank(song, rank);
    Output::ok(song.name + ": rank " + Ranks::toString(song.rank) + " -> " + Ranks::toString(rank));
    return 0;
}
