/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Library.h                                              ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 22:54:22 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 22:54:37 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include "core/Rank.h"
#include "library/LibraryEntry.h"

#include <string>

class Library
{
    private:
        std::string _root;

        void requireRoot() const;

    public:
        explicit Library(const std::string &root);

        std::string folderPath(Rank rank) const;
        std::string path(Rank rank, const std::string &name) const;
        bool exists(Rank rank, const std::string &name) const;

        LibraryListing list() const;
        void move(const std::string &name, Rank from, Rank to);
};
