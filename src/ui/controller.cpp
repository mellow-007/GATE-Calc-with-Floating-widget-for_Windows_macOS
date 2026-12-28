#include "controller.h"
#include <algorithm>
#ifdef LAYOUT_2027
#include "help_gen_2027.h"
#else
#include "help_gen.h"
#endif

namespace {
bool inside(const Rc& r, float x, float y) { return x >= r.x && x < r.x + r.w && y >= r.y && y < r.y + r.h; }
}

std::string keyName(const char* id) {
    const std::string s = id;
    if (s.rfind("keyPad_UserInput", 0) == 0) return "";
    if (s.rfind("keyPad_btn", 0) == 0) return s.substr(10);
    return s.rfind("keyPad_", 0) == 0 ? s.substr(7) : "";
}

Rc Controller::minRect() const {
    if (mini) return {141, 13, 16, 16};                    // maximise icon
    return {R_MIN.x, R_CLOSE.y, R_CLOSE.w, R_CLOSE.h};     // the 3px bar gets a full-height hit area
}
Rc Controller::closeRect() const {
    return mini ? Rc{171, 13, R_CLOSE.w, R_CLOSE.h} : R_CLOSE;
}
float Controller::maxScroll() const { return std::max(0.0f, HELP_TEXT_H * HELP_GAP + SWITCH_SPACE - HELP_VIEW_H); }
Rc Controller::thumbRect() const {
    const float total = HELP_TEXT_H * HELP_GAP + SWITCH_SPACE;
    const float h = std::max(30.0f, R_SCROLL.h * HELP_VIEW_H / total);
    return {R_SCROLL.x, R_SCROLL.y + (R_SCROLL.h - h) * (maxScroll() > 0 ? scroll / maxScroll() : 0), R_SCROLL.w, h};
}
void Controller::scrollTo(float v) { scroll = std::min(maxScroll(), std::max(0.0f, v)); }

Target Controller::hit(float x, float y) const {
    if (x < 0 || y < 0 || x >= width() || y >= height()) return {};
    if (inside(closeRect(), x, y)) return {Part::Close};
    if (inside(minRect(), x, y)) return {Part::MinMax};
    if (!mini && inside(R_HELP, x, y)) return {Part::Help};
    if (y < R_HEADER.y + R_HEADER.h) return {Part::Header};
    if (mini) return {};
    if (help) {
        const Rc sw{R_SWITCH.x, R_SWITCH.y - scroll, R_SWITCH.w, R_SWITCH.h};
        if (inside(R_HELPVIEW, x, y) && inside(sw, x, y)) return {Part::Switch};
        if (inside(R_HELPVIEW, x, y)) {
            const float cy = y + scroll;  // position in the unscrolled page
            if (inside(R_OPACITY, x, cy)) return {Part::OpacitySwitch};
            for (int i = 0; i < 2; ++i)
                if (opacityOn && inside(R_SLIDERS[i], x, cy)) return {Part::Slider, i};
        }
        if (inside(thumbRect(), x, y)) return {Part::ScrollThumb};
        if (inside(R_SCROLL, x, y)) return {Part::ScrollTrack};
        return {};
    }
    for (int i = 0; i < 2; ++i)
        if (inside(RADIOS[i], x, y)) return {Part::Radio, i};
    int i = 0;
    for (const Box& b : BOXES) {
        if (!keyName(b.id).empty() && inside(b.r, x, y)) return {Part::Key, i};
        ++i;
    }
    return {};
}

void Controller::move(float x, float y) {
    if (pressed.part == Part::ScrollThumb) {
        const float range = R_SCROLL.h - thumbRect().h;
        if (range > 0) scrollTo((y - grab - R_SCROLL.y) / range * maxScroll());
    }
    if (pressed.part == Part::Slider) slide(pressed.index, x);
    hover = hit(x, y);
}

void Controller::slide(int index, float x) {
    const Rc& r = R_SLIDERS[index];
    const float p = std::min(1.0f, std::max(0.0f, (x - r.x) / r.w));
    opacity[index] = MIN_OPACITY + static_cast<int>(p * (100 - MIN_OPACITY) + 0.5f);
}

void Controller::down(float x, float y) {
    hover = pressed = hit(x, y);
    if (pressed.part == Part::Slider) slide(pressed.index, x);
    if (pressed.part == Part::ScrollThumb) grab = y - thumbRect().y;
    if (pressed.part == Part::ScrollTrack)
        scrollTo(scroll + (y < thumbRect().y ? -HELP_VIEW_H : HELP_VIEW_H) * 0.875f);
}

// Like a browser click: it only counts if the button is released where it was pressed.
Action Controller::up(float x, float y) {
    const Target was = pressed, now = hit(x, y);
    pressed = Target{};
    hover = now;
    if (was.part == Part::Slider) return Action::Opacity;  // save, wherever the drag ended
    if (was != now) return Action::None;
    Action result = Action::None;
    switch (now.part) {
    case Part::Key: engine.press(keyName(BOXES[now.index].id)); break;
    case Part::Radio: degrees = now.index == 0; engine.setDegrees(degrees); break;
    case Part::Help: help = !help; result = Action::Resize; break;
    case Part::MinMax: mini = !mini; result = Action::Resize; break;
    case Part::Close: return Action::Close;
    case Part::OpacitySwitch: opacityOn = !opacityOn; result = Action::Opacity; break;
    case Part::Switch: onTop = !onTop; result = Action::OnTop; break;
    default: break;
    }
    if (result == Action::Resize) hover = hit(x, y);  // the layout under the pointer changed
    return result;
}

void Controller::wheel(float notches) {
    if (help && !mini) scrollTo(scroll - notches * 100);
}

// The engine only says whether memory is shown; the fade starts the first time that answer changes.
float Controller::memoryAlpha(double now) {
    const auto at = [&](double t) {
        const double p = std::min(1.0, std::max(0.0, (t - fadeStart) / 1000.0));
        const float to = memTarget ? 1.0f : 0.0f;
        return fadeFrom + (to - fadeFrom) * static_cast<float>(p * p * (3 - 2 * p));
    };
    if (engine.memoryShown() != memTarget) {
        const float current = at(now);
        fadeFrom = current;
        fadeStart = now;
        memTarget = engine.memoryShown();
    }
    return at(now);
}
