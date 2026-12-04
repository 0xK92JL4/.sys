/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  SongRepository.cpp                                     ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 23:02:17 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 23:02:23 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "db/SongRepository.h"
#include "core/MusicError.h"

namespace
{
    static const char *const COLUMNS = "id, name, rank, score";
}

SongRepository::SongRepository(Database &db)
    : _db(db)
{
}

Song SongRepository::fromRow(const Statement &row)
{
    Song song;

    song.id = row.columnInt(0);
    song.name = row.columnText(1);
    song.rank = Ranks::parse(row.columnText(2));
    if (!row.columnIsNull(3))
    {
        song.score = row.columnInt(3);
    }
    return song;
}

void SongRepository::requireChange(int id) const
{
    if (_db.changes() == 0)
    {
        throw MusicError("no song with id " + std::to_string(id));
    }
}

int SongRepository::insert(const std::string &name, Rank rank)
{
    Statement stmt(_db, "INSERT INTO songs (name, rank) VALUES (?, ?)");

    stmt.bindText(1, name);
    stmt.bindText(2, Ranks::toString(rank));
    stmt.step();
    return static_cast<int>(_db.lastInsertId());
}

void SongRepository::remove(int id)
{
    Statement stmt(_db, "DELETE FROM songs WHERE id = ?");

    stmt.bindInt(1, id);
    stmt.step();
    requireChange(id);
}

std::optional<Song> SongRepository::findById(int id) const
{
    Statement stmt(_db, std::string("SELECT ") + COLUMNS + " FROM songs WHERE id = ?");

    stmt.bindInt(1, id);
    if (!stmt.step())
    {
        return std::nullopt;
    }
    return fromRow(stmt);
}

std::optional<Song> SongRepository::findByName(const std::string &name) const
{
    Statement stmt(_db, std::string("SELECT ") + COLUMNS + " FROM songs WHERE name = ?");

    stmt.bindText(1, name);
    if (!stmt.step())
    {
        return std::nullopt;
    }
    return fromRow(stmt);
}

std::vector<Song> SongRepository::all() const
{
    Statement stmt(_db, std::string("SELECT ") + COLUMNS + " FROM songs ORDER BY id");
    std::vector<Song> songs;

    while (stmt.step())
    {
        songs.push_back(fromRow(stmt));
    }
    return songs;
}

void SongRepository::updateRank(int id, Rank rank)
{
    Statement stmt(_db, "UPDATE songs SET rank = ? WHERE id = ?");

    stmt.bindText(1, Ranks::toString(rank));
    stmt.bindInt(2, id);
    stmt.step();
    requireChange(id);
}

void SongRepository::updateScore(int id, int score)
{
    Statement stmt(_db, "UPDATE songs SET score = ? WHERE id = ?");

    stmt.bindInt(1, score);
    stmt.bindInt(2, id);
    stmt.step();
    requireChange(id);
}
