/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  SongRepository.h                                       ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 23:02:01 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 23:02:09 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include "core/Rank.h"
#include "core/Song.h"
#include "db/Database.h"
#include "db/Statement.h"

#include <optional>
#include <string>
#include <vector>

class SongRepository
{
    private:
        Database &_db;

        static Song fromRow(const Statement &row);
        void requireChange(int id) const;

    public:
        explicit SongRepository(Database &db);

        int insert(const std::string &name, Rank rank);
        void remove(int id);
        std::optional<Song> findById(int id) const;
        std::optional<Song> findByName(const std::string &name) const;
        std::vector<Song> all() const;
        void updateRank(int id, Rank rank);
        void updateScore(int id, int score);
};
