/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  ReportPrinter.cpp                                      ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:56:38 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/22 13:52:57 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "commands/ReportPrinter.h"

#include "ui/Output.h"

#include <algorithm>

namespace
{
    static const std::size_t MAX_SHOWN = 10;
    static const std::size_t MAX_SHOWN_NOTIFICATION = 3;

    std::size_t limit()
    {
        return Output::notifying() ? MAX_SHOWN_NOTIFICATION : MAX_SHOWN;
    }

    std::string countOf(std::size_t count, const std::string &label)
    {
        return std::to_string(count) + " " + label;
    }
}

std::string ReportPrinter::summary(const Report &report)
{
    static const std::pair<IssueKind, const char *> LABELS[] = {
        {IssueKind::Duplicate, "duplicate"},
        {IssueKind::Misplaced, "misplaced"},
        {IssueKind::Missing, "missing"},
        {IssueKind::Untracked, "not in DB"}
    };
    std::string text;

    for (const auto &label : LABELS)
    {
        std::size_t count = report.count(label.first);

        if (count > 0)
        {
            text += (text.empty() ? "" : ", ") + countOf(count, label.second);
        }
    }
    return text;
}

std::string ReportPrinter::hint(const Report &report)
{
    std::string text;

    if (report.count(IssueKind::Missing) > 0 || report.count(IssueKind::Untracked) > 0)
    {
        text += "run 'music-cli scan' for missing / untracked files";
    }
    if (report.count(IssueKind::Misplaced) > 0)
    {
        text += (text.empty() ? "" : "; ") + std::string("run 'music-cli organize' for misplaced files");
    }
    if (report.count(IssueKind::Duplicate) > 0)
    {
        text += (text.empty() ? "" : "; ") + std::string("fix duplicate filenames by hand");
    }
    return text;
}

void ReportPrinter::printWarnings(const Report &report)
{
    printWarnings(report.warnings);
}

void ReportPrinter::printWarnings(const std::vector<std::string> &warnings)
{
    std::size_t shown = std::min(warnings.size(), limit());

    for (std::size_t i = 0; i < shown; ++i)
    {
        Output::warn(warnings[i]);
    }
    if (warnings.size() > shown)
    {
        Output::warn("... and " + std::to_string(warnings.size() - shown) + " more");
    }
}

void ReportPrinter::print(const Report &report)
{
    std::size_t shown = std::min(report.errors.size(), limit());

    for (std::size_t i = 0; i < shown; ++i)
    {
        Output::error(report.errors[i].message);
    }
    if (report.errors.size() > shown)
    {
        Output::error("... and " + std::to_string(report.errors.size() - shown) + " more");
    }

    printWarnings(report);

    if (report.ok())
    {
        std::string detail = std::to_string(report.songCount) + " songs";

        if (!report.warnings.empty())
        {
            detail += ", " + std::to_string(report.warnings.size()) + " warnings";
        }
        Output::ok("Music integrity check PASSED (" + detail + ")");
    }
    else
    {
        Output::error("Music integrity check FAILED: " + summary(report));
        Output::info("hint: " + hint(report));
    }
}
