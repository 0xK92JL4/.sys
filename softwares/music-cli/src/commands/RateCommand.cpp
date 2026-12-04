/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  RateCommand.cpp                                        ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:56:51 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 22:56:54 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "commands/RateCommand.h"
#include "commands/SongTarget.h"
#include "core/Parse.h"
#include "ui/Output.h"

std::string RateCommand::name() const
{
    return "rate";
}

std::string RateCommand::syntax() const
{
    return "rate <id|--current> <score>";
}

std::string RateCommand::description() const
{
    return "set a song's score (any integer, 0-100 is the convention)";
}

std::vector<std::string> RateCommand::flags() const
{
    return {"--current"};
}

int RateCommand::execute(Context &context, const Args &args)
{
    SongTarget target = SongTarget::resolve(context, args, syntax());
    int score = Parse::integer(target.value(args), "score");
    const Song &song = target.song();
    std::string before = song.score ? std::to_string(*song.score) : "-";

    context.songs().updateScore(song.id, score);
    Output::ok(song.name + ": score " + before + " -> " + std::to_string(score));
    return 0;
}
