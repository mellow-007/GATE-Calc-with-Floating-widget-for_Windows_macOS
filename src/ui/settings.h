// settings.ini: window position and the always-on-top choice. Portable.
#pragma once
#include <string>

struct Settings {
    bool hasPosition = false, onTop = false, opacityOn = false;
    int calcOpacity = 100, widgetOpacity = 100;
    int x = 0, y = 0;
};
Settings parseSettings(const std::string& text);
std::string formatSettings(const Settings& s);
