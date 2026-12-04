/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  ReportPrinter.h                                        ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:56:26 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 22:56:36 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include "services/Report.h"

#include <string>
#include <vector>

class ReportPrinter
{
    private:
        ReportPrinter() = delete;

        static std::string summary(const Report &report);

    public:
        static void print(const Report &report);
        static void printWarnings(const Report &report);
        static void printWarnings(const std::vector<std::string> &warnings);
        static std::string hint(const Report &report);
};
