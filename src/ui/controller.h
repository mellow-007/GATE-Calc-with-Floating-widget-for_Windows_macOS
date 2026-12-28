// Window state and mouse handling. Portable (no Windows headers).
// Coordinates are CSS pixels (= DIPs) from the panel's top-left corner.
#pragma once
#include <string>
#include "../engine.h"
#ifdef LAYOUT_2027
#include "layout_gen_2027.h"
constexpr float DISPLAY_TEXT = 11, DY = -3;
#else
#include "layout_gen.h"
constexpr float DISPLAY_TEXT = 20, DY = 0;
#endif
constexpr float HELP_FONT = 0.92f, HELP_GAP = 1.12f;  // smaller text, more space between lines
constexpr float DX = PANEL_W - 463;  // extra width over the old panel

constexpr float WIDGET_W = 200, WIDGET_H = 51;   // minimised bar
constexpr float HELP_H = 334 + DY;                    // the original panel is 5px taller on the Help page
constexpr float SWITCH_SPACE = 132;              // "Always on top" and opacity rows added above the help text
constexpr Rc R_HELPVIEW = {11, 54 + DY, 435 + DX, 263};
constexpr Rc R_SWITCH = {21, 64 + DY, 415 + DX, 32};       // where it sits when scrolled to the top
constexpr Rc R_SCROLL = {448 + DX, 54 + DY, 8, 263};
constexpr Rc R_OPACITY = {21, 102 + DY, 415 + DX, 32};     // opacity on/off row, same scrolling as R_SWITCH
constexpr Rc R_SLIDERS[2] = {{181, 134 + DY, 200, 28}, {181, 164 + DY, 200, 28}};  // 0 = calculator, 1 = widget
constexpr int MIN_OPACITY = 30;                  // percent; lower would be hard to find again

enum class Part { None, Header, Key, Radio, Help, MinMax, Close, Switch, ScrollThumb, ScrollTrack, OpacitySwitch, Slider };
struct Target {
    Part part = Part::None;
    int index = 0;  // BOXES index for Key, 0 = Deg / 1 = Rad for Radio
    bool operator==(const Target& o) const { return part == o.part && index == o.index; }
    bool operator!=(const Target& o) const { return !(*this == o); }
};
// What the window has to do after a mouse release.
enum class Action { None, Close, Resize, OnTop, Opacity };

// "keyPad_btn7" -> "7", "keyPad_MS" -> "MS"; empty for the two displays.
std::string keyName(const char* id);

class Controller {
public:
    Engine engine;
    bool degrees = true, help = false, mini = false, onTop = false;
    bool opacityOn = false;
    int opacity[2] = {100, 100};  // percent: calculator, widget
    int activeOpacity() const { return opacityOn ? opacity[mini ? 1 : 0] : 100; }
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
    void slide(int index, float x);
};
