/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  IntegrityChecker.h                                     ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 23:00:12 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 23:00:14 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include "db/SongRepository.h"
#include "library/Library.h"
#include "services/Report.h"

enum class CheckMode
{
    Full,
    Scan
};

class IntegrityChecker
{
    private:
        const SongRepository &_songs;
        const Library &_library;

    public:
        IntegrityChecker(const SongRepository &songs, const Library &library);

        Report run(CheckMode mode) const;
};
