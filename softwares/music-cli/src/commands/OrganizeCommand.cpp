/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  OrganizeCommand.cpp                                    ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:56:08 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/23 10:36:55 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "commands/OrganizeCommand.h"
#include "services/Organizer.h"
#include "ui/Output.h"

namespace
{
    std::string describe(const OrganizeMove &move)
    {
        return move.name + ": " + Ranks::toString(move.from) + " -> " + Ranks::toString(move.to);
    }
}

std::string OrganizeCommand::name() const
{
    return "organize";
}

std::string OrganizeCommand::syntax() const
{
    return "organize [--dry-run]";
}

std::string OrganizeCommand::description() const
{
    return "move misplaced files to the folder of their database rank";
}

std::vector<std::string> OrganizeCommand::flags() const
{
    return {"--dry-run"};
}

int OrganizeCommand::execute(Context &context, const Args &args)
{
    Organizer organizer(context.library(), context.songs());
    OrganizePlan plan = organizer.plan();

    if (plan.moves.empty() && plan.skipped.empty())
    {
        Output::ok("everything is already in place");
        return 0;
    }

    for (const std::string &problem : plan.skipped)
    {
        Output::error(problem);
    }

    if (args.hasFlag("--dry-run"))
    {
        for (const OrganizeMove &move : plan.moves)
        {
            Output::info("  would move " + describe(move));
        }
        Output::info("dry run, nothing moved (" + std::to_string(plan.moves.size()) + " to move)");
        return plan.skipped.empty() ? 0 : 1;
    }

    OrganizeResult result = organizer.apply(plan);

    for (const OrganizeMove &move : result.moved)
    {
        Output::info("  moved " + describe(move));
    }
    for (const std::string &failure : result.failed)
    {
        Output::error(failure);
    }

    if (!result.moved.empty())
    {
        Output::ok(std::to_string(result.moved.size()) + " file(s) moved");
    }

    std::size_t problems = plan.skipped.size() + result.failed.size();
    if (problems > 0)
    {
        Output::error(std::to_string(problems) + " file(s) could not be organized (see above)");
        return 1;
    }
    return 0;
}
