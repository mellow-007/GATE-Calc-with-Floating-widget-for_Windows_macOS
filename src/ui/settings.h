// settings.ini: window position and the always-on-top choice. Portable.
#pragma once
#include <string>

struct Settings {
    bool hasPosition = false, onTop = false;
    int x = 0, y = 0;
};
Settings parseSettings(const std::string& text);
std::string formatSettings(const Settings& s);
