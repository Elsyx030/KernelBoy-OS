#include "screen.hpp"

Screen ScreenManager::getCurrent() const {
    return current;
}

void ScreenManager::open(Screen screen) {
    current = screen;
}

void ScreenManager::back() {
    current = Screen::MAIN;
}

bool ScreenManager::isMain() const {
    return current == Screen::MAIN;
}

void ScreenManager::select(int selected) {
    switch (selected) {
        case 0:
            open(Screen::PLAY);
            break;
        case 1:
            open(Screen::LIBRARY);
            break;
        case 2:
            open(Screen::SETTINGS);
            break;
        case 3:
            open(Screen::SYSTEM);
            break;
    }
}
