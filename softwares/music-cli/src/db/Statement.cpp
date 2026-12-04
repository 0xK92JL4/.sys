/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Statement.cpp                                          ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 23:01:49 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/23 21:10:23 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "db/Statement.h"
#include "core/MusicError.h"

#include <sqlite3.h>

Statement::Statement(const Database &db, const std::string &sql)
    : _db(db.handle())
    , _stmt(nullptr)
{
    if (_db == nullptr)
    {
        throw MusicError("database error: database is closed");
    }
    check(sqlite3_prepare_v2(_db, sql.c_str(), -1, &_stmt, nullptr));
}

Statement::~Statement()
{
    sqlite3_finalize(_stmt);
}

void Statement::check(int code) const
{
    if (code != SQLITE_OK && code != SQLITE_ROW && code != SQLITE_DONE)
    {
        throw MusicError(std::string("database error: ") + sqlite3_errmsg(_db));
    }
}

void Statement::bindInt(int index, int value)
{
    check(sqlite3_bind_int(_stmt, index, value));
}

void Statement::bindText(int index, const std::string &value)
{
    check(sqlite3_bind_text(_stmt, index, value.c_str(), -1, SQLITE_TRANSIENT));
}

bool Statement::step()
{
    int code = sqlite3_step(_stmt);

    check(code);
    return code == SQLITE_ROW;
}

int Statement::columnInt(int column) const
{
    return sqlite3_column_int(_stmt, column);
}

std::string Statement::columnText(int column) const
{
    const unsigned char *text = sqlite3_column_text(_stmt, column);

    return text == nullptr ? "" : reinterpret_cast<const char *>(text);
}

bool Statement::columnIsNull(int column) const
{
    return sqlite3_column_type(_stmt, column) == SQLITE_NULL;
}
