/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Statement.h                                            ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 23:01:41 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 23:01:48 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include "db/Database.h"

#include <string>

struct sqlite3_stmt;

class Statement
{
    private:
        sqlite3 *_db;
        sqlite3_stmt *_stmt;

        void check(int code) const;

    public:
        Statement(const Database &db, const std::string &sql);
        ~Statement();
        Statement(const Statement &) = delete;
        Statement &operator=(const Statement &) = delete;

        void bindInt(int index, int value);
        void bindText(int index, const std::string &value);
        void bindNull(int index);

        bool step();
        int columnInt(int column) const;
        std::string columnText(int column) const;
        bool columnIsNull(int column) const;
};
