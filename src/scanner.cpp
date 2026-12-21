#include "scanner.hpp"

#include <sqlite3.h>
#include <filesystem>
#include <iostream>
#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace fs = std::filesystem;

bool scanGames(
    const std::string& romDirectory,
    const std::string& databasePath
) {
    sqlite3* db = nullptr;
    sqlite3_stmt* statement = nullptr;
    int count = 0;

    if (sqlite3_open_v2(databasePath.c_str(), &db,
            SQLITE_OPEN_READWRITE, nullptr) != SQLITE_OK) {
        std::cerr << "Database open failed\n";
        sqlite3_close(db);
        return false;
    }

    auto execute = [&](const char* sql) {
        if (sqlite3_exec(db, sql, nullptr, nullptr,
                         nullptr) != SQLITE_OK) {
            throw std::runtime_error(sqlite3_errmsg(db));
        }
    };

    try {
        sqlite3_busy_timeout(db, 3000);

        execute("PRAGMA foreign_keys = ON;");
        execute("BEGIN IMMEDIATE;");
        execute("UPDATE games SET available = 0;");

        const char* sql = R"SQL(
            INSERT INTO games
                (title, filepath, platform_id, available)
            SELECT ?, ?, id, 1
            FROM platforms
            WHERE extension = ?
            ON CONFLICT(filepath) DO UPDATE SET
                available = 1,
                platform_id = excluded.platform_id;
        )SQL";

        if (sqlite3_prepare_v2(db, sql, -1,
                &statement, nullptr) != SQLITE_OK) {
            throw std::runtime_error(sqlite3_errmsg(db));
        }

        for (const auto& entry :
             fs::recursive_directory_iterator(romDirectory)) {

            if (entry.is_symlink() ||
                !entry.is_regular_file()) {
                continue;
            }

            std::string extension =
                entry.path().extension().string();

            std::transform(
                extension.begin(),
                extension.end(),
                extension.begin(),
                [](unsigned char c) {
                    return std::tolower(c);
                }
            );

            std::string title = entry.path().stem().string();

            std::string filepath =
                entry.path().lexically_relative(romDirectory)
                .generic_string();

            sqlite3_reset(statement);
            sqlite3_clear_bindings(statement);

            auto bind = [&](int index,
                            const std::string& value) {
                if (sqlite3_bind_text(statement, index,
                        value.c_str(), -1,
                        SQLITE_TRANSIENT) != SQLITE_OK) {
                    throw std::runtime_error(sqlite3_errmsg(db));
                }
            };

            bind(1, title);
            bind(2, filepath);
            bind(3, extension);

            if (sqlite3_step(statement) != SQLITE_DONE) {
                throw std::runtime_error(sqlite3_errmsg(db));
            }

            if (sqlite3_changes(db) > 0) {
                std::cout << "[FOUND] " << title
                          << " (" << extension << ")\n";
                ++count;
            }
        }

        execute("COMMIT;");

        std::cout << "Games detected: "
                  << count << '\n';

    } catch (const std::exception& error) {
        std::cerr << "Scan failed: "
                  << error.what() << '\n';

        sqlite3_exec(db, "ROLLBACK;",
                     nullptr, nullptr, nullptr);

        sqlite3_finalize(statement);
        sqlite3_close(db);
        return false;
    }

    sqlite3_finalize(statement);
    sqlite3_close(db);

    return true;
}
