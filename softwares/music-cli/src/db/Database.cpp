/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Database.cpp                                           ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 23:01:55 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 23:02:00 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "db/Database.h"
#include "core/MusicError.h"

#include <filesystem>
#include <sqlite3.h>

namespace
{
    static const char *const SCHEMA =
        "CREATE TABLE IF NOT EXISTS songs ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "name TEXT UNIQUE NOT NULL, "
        "rank TEXT NOT NULL, "
        "score INTEGER)";

    void createParentDirectory(const std::string &path)
    {
        std::filesystem::path parent = std::filesystem::path(path).parent_path();
        std::error_code error;

        if (parent.empty())
        {
            return;
        }
        std::filesystem::create_directories(parent, error);
        if (error)
        {
            throw MusicError("cannot create directory '" + parent.string() + "': " + error.message());
        }
    }
}

Database::Database(const std::string &path)
    : _handle(nullptr)
{
    createParentDirectory(path);

    if (sqlite3_open(path.c_str(), &_handle) != SQLITE_OK)
    {
        std::string message = lastError();

        close();
        throw MusicError("cannot open database '" + path + "': " + message);
    }

    try
    {
        createSchema();
    }
    catch (...)
    {
        close();
        throw;
    }
}

Database::~Database()
{
    close();
}

void Database::createSchema()
{
    exec(SCHEMA);
}

sqlite3 *Database::handle() const
{
    return _handle;
}

std::string Database::lastError() const
{
    if (_handle == nullptr)
    {
        return "database is closed";
    }
    return sqlite3_errmsg(_handle);
}

void Database::exec(const std::string &sql)
{
    if (_handle == nullptr)
    {
        throw MusicError("database error: database is closed");
    }
    if (sqlite3_exec(_handle, sql.c_str(), nullptr, nullptr, nullptr) != SQLITE_OK)
    {
        throw MusicError("database error: " + lastError());
    }
}

int Database::changes() const
{
    return sqlite3_changes(_handle);
}

long long Database::lastInsertId() const
{
    return sqlite3_last_insert_rowid(_handle);
}

void Database::close()
{
    if (_handle != nullptr)
    {
        sqlite3_close(_handle);
        _handle = nullptr;
    }
}
