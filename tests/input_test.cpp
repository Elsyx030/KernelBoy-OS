#include "input.hpp"
#include <cassert>
#include <iostream>

int main() {
    assert(moveSelection(0, Direction::RIGHT) == 1);
    assert(moveSelection(1, Direction::LEFT) == 0);
    assert(moveSelection(0, Direction::DOWN) == 2);
    assert(moveSelection(2, Direction::UP) == 0);
    assert(moveSelection(3, Direction::LEFT) == 2);
    assert(moveSelection(3, Direction::UP) == 1);

    std::cout << "All input tests passed!\n";

    return 0;
}
