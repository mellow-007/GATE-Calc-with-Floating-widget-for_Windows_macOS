// Window state and mouse handling. Portable (no Windows headers).
// Coordinates are CSS pixels (= DIPs) from the panel's top-left corner.
#pragma once
#include <string>
#include "../engine.h"
#include "layout_gen.h"

constexpr float WIDGET_W = 200, WIDGET_H = 51;   // minimised bar
constexpr float HELP_H = 334;                    // the original panel is 5px taller on the Help page
constexpr float SWITCH_SPACE = 32;               // "Always on top" row added above the help text
constexpr Rc R_HELPVIEW = {11, 54, 435, 263};
constexpr Rc R_SWITCH = {21, 64, 415, 32};       // where it sits when scrolled to the top
constexpr Rc R_SCROLL = {448, 54, 8, 263};

enum class Part { None, Header, Key, Radio, Help, MinMax, Close, Switch, ScrollThumb, ScrollTrack };
struct Target {
    Part part = Part::None;
    int index = 0;  // BOXES index for Key, 0 = Deg / 1 = Rad for Radio
    bool operator==(const Target& o) const { return part == o.part && index == o.index; }
    bool operator!=(const Target& o) const { return !(*this == o); }
};
// What the window has to do after a mouse release.
enum class Action { None, Close, Resize, OnTop };

// "keyPad_btn7" -> "7", "keyPad_MS" -> "MS"; empty for the two displays.
std::string keyName(const char* id);

class Controller {
public:
    Engine engine;
    bool degrees = true, help = false, mini = false, onTop = false;
    Target hover, pressed;
    float scroll = 0;

    float width() const { return mini ? WIDGET_W : PANEL_W; }
    float height() const { return mini ? WIDGET_H : help ? HELP_H : PANEL_H; }
    Rc minRect() const;
    Rc closeRect() const;
    float maxScroll() const;
    Rc thumbRect() const;

    Target hit(float x, float y) const;
    void move(float x, float y);
    void leave() { hover = Target{}; }
    void down(float x, float y);
    Action up(float x, float y);
    void cancel() { pressed = Target{}; }  // mouse capture lost
    void wheel(float notches);             // positive = away from the user (scroll up)

    // "M" indicator with the original's 1 second fade. now is in milliseconds.
    float memoryAlpha(double now);
    bool fading(double now) const { return now < fadeStart + 1000; }

private:
    double fadeStart = -1000;
    float fadeFrom = 0;
    bool memTarget = false;
    float grab = 0;  // pointer offset inside the scroll thumb
    void scrollTo(float v);
};
