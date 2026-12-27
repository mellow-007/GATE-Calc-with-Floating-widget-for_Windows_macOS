#include "settings.h"
#include <cstdlib>
#include <sstream>

Settings parseSettings(const std::string& text) {
    Settings s;
    bool hasX = false, hasY = false;
    std::istringstream in(text);
    for (std::string line; std::getline(in, line);) {
        const size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        const std::string key = line.substr(0, eq);
        const char* value = line.c_str() + eq + 1;
        char* end = nullptr;
        const long n = std::strtol(value, &end, 10);
        if (end == value || n < -100000 || n > 100000) continue;  // ignore damaged lines
        if (key == "x") { s.x = static_cast<int>(n); hasX = true; }
        else if (key == "y") { s.y = static_cast<int>(n); hasY = true; }
        else if (key == "ontop") s.onTop = n != 0;
        else if (key == "opacity") s.opacityOn = n != 0;
        else if (key == "calcopacity" && n >= 30 && n <= 100) s.calcOpacity = static_cast<int>(n);
        else if (key == "widgetopacity" && n >= 30 && n <= 100) s.widgetOpacity = static_cast<int>(n);
    }
    s.hasPosition = hasX && hasY;
    return s;
}

std::string formatSettings(const Settings& s) {
    std::ostringstream out;
    if (s.hasPosition) out << "x=" << s.x << "\ny=" << s.y << "\n";
    out << "ontop=" << (s.onTop ? 1 : 0) << "\n";
    out << "opacity=" << (s.opacityOn ? 1 : 0) << "\ncalcopacity=" << s.calcOpacity
        << "\nwidgetopacity=" << s.widgetOpacity << "\n";
    return out.str();
}
