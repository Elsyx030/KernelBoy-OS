#pragma once

enum class Screen {
    MAIN,
    PLAY,
    LIBRARY,
    SETTINGS,
    SYSTEM
};

class ScreenManager {
private:
    Screen current = Screen::MAIN;

public:
    Screen getCurrent() const;
    void open(Screen screen);
    void back();
    bool isMain() const;
    void select(int selected);
};
