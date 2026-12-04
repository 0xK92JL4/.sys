/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Database.h                                             ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 23:01:37 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 23:01:39 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#pragma once

#include <string>

struct sqlite3;

class Database
{
    private:
        sqlite3 *_handle;

        void createSchema();

    public:
        explicit Database(const std::string &path);
        ~Database();
        Database(const Database &) = delete;
        Database &operator=(const Database &) = delete;

        sqlite3 *handle() const;
        std::string lastError() const;
        void exec(const std::string &sql);
        int changes() const;
        long long lastInsertId() const;
        void close();
};
