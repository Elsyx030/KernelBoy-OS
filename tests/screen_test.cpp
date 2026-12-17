#include "screen.hpp"
#include <cassert>
#include <iostream>

int main() {
    ScreenManager manager;

    assert(manager.isMain());

    manager.select(0);
    assert(manager.getCurrent() == Screen::PLAY);

    manager.back();
    assert(manager.isMain());

    manager.select(1);
    assert(manager.getCurrent() == Screen::LIBRARY);

    manager.back();

    manager.select(2);
    assert(manager.getCurrent() == Screen::SETTINGS);

    manager.back();

    manager.select(3);
    assert(manager.getCurrent() == Screen::SYSTEM);

    manager.back();
    assert(manager.isMain());

    manager.select(99);
    assert(manager.isMain());

    std::cout << "All screen tests passed!\n";

    return 0;
}
