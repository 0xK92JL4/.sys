/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Report.h                                               ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:58:37 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 22:58:55 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

enum class IssueKind
{
    Duplicate,
    Misplaced,
    Missing,
    Untracked
};

struct Issue
{
    IssueKind kind;
    std::string message;
};

struct Report
{
    std::size_t songCount = 0;
    std::vector<Issue> errors;
    std::vector<std::string> warnings;

    bool ok() const
    {
        return errors.empty();
    }

    std::size_t count(IssueKind kind) const
    {
        return std::count_if(errors.begin(), errors.end(),
            [kind](const Issue &issue)
            {
                return issue.kind == kind;
            });
    }
};
