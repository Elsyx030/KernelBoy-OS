#pragma once

enum class Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

int moveSelection(int selected, Direction direction);
