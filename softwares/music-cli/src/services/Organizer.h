/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Organizer.h                                            ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:58:00 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 22:58:15 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include "db/SongRepository.h"
#include "library/Library.h"

#include <string>
#include <vector>

struct OrganizeMove
{
    std::string name;
    Rank from;
    Rank to;
};

struct OrganizePlan
{
    std::vector<OrganizeMove> moves;
    std::vector<std::string> skipped;
};

struct OrganizeResult
{
    std::vector<OrganizeMove> moved;
    std::vector<std::string> failed;
};

class Organizer
{
    private:
        Library &_library;
        const SongRepository &_songs;

    public:
        Organizer(Library &library, const SongRepository &songs);

        OrganizePlan plan() const;
        OrganizeResult apply(const OrganizePlan &plan);
};
