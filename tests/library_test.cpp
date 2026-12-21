#include "library.hpp"
#include <sqlite3.h>
#include <filesystem>
#include <iostream>
#include <unistd.h>

int main() {
    auto path = std::filesystem::temp_directory_path()
        / ("kernelboy-library-" +
           std::to_string(getpid()) + ".db");

    sqlite3* db = nullptr;

    if (sqlite3_open(path.c_str(), &db) != SQLITE_OK) {
        sqlite3_close(db);
        return 1;
    }

    const char* sql = R"SQL(
        CREATE TABLE platforms (
            id INTEGER PRIMARY KEY,
            name TEXT
        );

        CREATE TABLE games (
            id INTEGER PRIMARY KEY,
            title TEXT,
            filepath TEXT,
            platform_id INTEGER,
            available INTEGER
        );

        INSERT INTO platforms VALUES (1, 'Game Boy');

        INSERT INTO games VALUES
            (1, 'SpaceRunner', 'space.gb', 1, 1),
            (2, 'KernelQuest', 'quest.gb', 1, 1),
            (3, 'RemovedGame', 'removed.gb', 1, 0);
    )SQL";

    int result = sqlite3_exec(db, sql, nullptr,
                              nullptr, nullptr);
    sqlite3_close(db);

    if (result != SQLITE_OK) {
        std::filesystem::remove(path);
        return 1;
    }

    GameLibrary library;

    bool loaded = library.load(path.string());
    std::filesystem::remove(path);

    if (!loaded || library.entries().size() != 2)
        return 1;

    if (library.current()->title != "KernelQuest")
        return 1;

    library.down();

    if (library.current()->title != "SpaceRunner")
        return 1;

    library.down();

    if (library.selection() != 0)
        return 1;

    library.up();

    if (library.selection() != 1)
        return 1;

    std::cout << "All library tests passed!\n";

    return 0;
}
