#include "library.hpp"
#include <sqlite3.h>
#include <iostream>
#include <utility>

bool GameLibrary::load(const std::string& databasePath) {
    sqlite3* db = nullptr;
    sqlite3_stmt* statement = nullptr;

    if (sqlite3_open_v2(databasePath.c_str(), &db,
            SQLITE_OPEN_READONLY, nullptr) != SQLITE_OK) {
        std::cerr << "Cannot open game database\n";
        sqlite3_close(db);
        return false;
    }

    const char* sql = R"SQL(
        SELECT g.id, g.title, p.name, g.filepath
        FROM games g
        JOIN platforms p ON g.platform_id = p.id
        WHERE g.available = 1
        ORDER BY g.title COLLATE NOCASE, g.id;
    )SQL";

    if (sqlite3_prepare_v2(db, sql, -1,
            &statement, nullptr) != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_close(db);
        return false;
    }

    std::vector<Game> loaded;
    int result;

    while ((result = sqlite3_step(statement)) == SQLITE_ROW) {
        Game game;

        game.id = sqlite3_column_int(statement, 0);

        game.title = reinterpret_cast<const char*>(
            sqlite3_column_text(statement, 1));

        game.platform = reinterpret_cast<const char*>(
            sqlite3_column_text(statement, 2));

        game.filepath = reinterpret_cast<const char*>(
            sqlite3_column_text(statement, 3));

        loaded.push_back(std::move(game));
    }

    if (result != SQLITE_DONE) {
        std::cerr << sqlite3_errmsg(db) << '\n';
    }

    sqlite3_finalize(statement);
    sqlite3_close(db);

    if (result != SQLITE_DONE) return false;

    games = std::move(loaded);
    selected = 0;

    return true;
}

void GameLibrary::up() {
    if (games.empty()) return;

    selected = selected == 0
        ? games.size() - 1
        : selected - 1;
}

void GameLibrary::down() {
    if (games.empty()) return;

    selected = (selected + 1) % games.size();
}

const Game* GameLibrary::current() const {
    return games.empty() ? nullptr : &games[selected];
}

const std::vector<Game>& GameLibrary::entries() const {
    return games;
}

std::size_t GameLibrary::selection() const {
    return selected;
}
