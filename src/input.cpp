#include "input.hpp"

int moveSelection(int selected, Direction direction) {
    switch (direction) {
        case Direction::UP:
            return (selected + 2) % 4;

        case Direction::DOWN:
            return (selected + 2) % 4;

        case Direction::LEFT:
            return selected ^ 1;

        case Direction::RIGHT:
            return selected ^ 1;
    }

    return selected;
}
