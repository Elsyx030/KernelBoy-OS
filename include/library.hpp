#pragma once

#include <string>
#include <vector>
#include <cstddef>

struct Game {
    int id;
    std::string title;
    std::string platform;
    std::string filepath;
};

class GameLibrary {
private:
    std::vector<Game> games;
    std::size_t selected = 0;

public:
    bool load(const std::string& databasePath);

    void up();
    void down();

    const Game* current() const;
    const std::vector<Game>& entries() const;
    std::size_t selection() const;
};
