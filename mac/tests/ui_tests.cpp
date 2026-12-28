// Drives the window logic with mouse events. Usage: ui_tests <vectors.tsv>
#include "../src/ui/controller.h"
#include "../src/ui/settings.h"
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

static int checks = 0, failures = 0;
#define CHECK(x) do { ++checks; if (!(x)) { if (++failures <= 20) std::cout << "FAIL line " << __LINE__ << ": " #x "\n"; } } while (0)

static Action click(Controller& c, const Rc& r) {
    const float x = r.x + r.w / 2, y = r.y + r.h / 2;
    c.down(x, y);
    return c.up(x, y);
}

int main(int argc, char** argv) {
    std::map<std::string, Rc> keys;
    for (const Box& b : BOXES)
        if (!keyName(b.id).empty()) keys[keyName(b.id)] = b.r;
    CHECK(keys.size() == 58 || keys.size() == sizeof(BOXES) / sizeof(BOXES[0]) - 2);

    // Every recorded sequence, entered by clicking the keys instead of calling the engine.
    std::ifstream in(argc > 1 ? argv[1] : "tests/vectors.tsv");
    CHECK(in.good());
    int vectors = 0;
    for (std::string line; std::getline(in, line);) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        std::string f[4];
        std::istringstream parts(line);
        for (auto& s : f) std::getline(parts, s, '|');
        if (f[0].empty()) continue;
        Controller c;
        std::istringstream seq(f[0]);
        for (std::string k; seq >> k;) {
            if (k == "rad" || k == "deg") { click(c, RADIOS[k == "rad" ? 1 : 0]); continue; }
            const std::string name = k == "." ? "Dot" : k;
            CHECK(keys.count(name) == 1);
            click(c, keys[name]);
        }
        ++vectors;
        CHECK(c.engine.entry() == f[1] && c.engine.expression() == f[2] && c.engine.memoryShown() == (f[3] == "1"));
    }
    CHECK(vectors > 100);

    Controller c;
    // A click only counts when released on the same key.
    const Rc seven = keys["7"], eight = keys["8"];
    c.down(seven.x + 2, seven.y + 2);
    CHECK(c.pressed.part == Part::Key);
    c.up(eight.x + 2, eight.y + 2);
    CHECK(c.engine.entry() == "0" && c.pressed.part == Part::None);

    // Minimise to the widget and back.
    click(c, keys["7"]);
    CHECK(click(c, c.minRect()) == Action::Resize && c.mini);
    CHECK(c.width() == 200 && c.height() == 51);
    CHECK(c.hit(seven.x + 2, seven.y + 2).part == Part::None);
    CHECK(c.hit(20, 20).part == Part::Header);
    CHECK(c.hit(R_HELP.x + 2, R_HELP.y + 2).part != Part::Help);
    CHECK(click(c, c.minRect()) == Action::Resize && !c.mini && c.engine.entry() == "7");

    // Help page: keys are inactive, the switch works, scrolling is limited.
    CHECK(click(c, R_HELP) == Action::Resize && c.help && c.height() == 334 + DY);
    click(c, keys["8"]);
    CHECK(c.engine.entry() == "7");
    CHECK(click(c, R_SWITCH) == Action::OnTop && c.onTop);
    CHECK(click(c, R_SWITCH) == Action::OnTop && !c.onTop);
    c.wheel(-100);
    CHECK(c.scroll == c.maxScroll() && c.scroll > 0);
    CHECK(c.hit(R_SWITCH.x + 20, R_SWITCH.y + 10).part != Part::Switch);
    c.wheel(100);
    CHECK(c.scroll == 0);
    Rc t = c.thumbRect();
    c.down(t.x + 2, t.y + 2);
    c.move(t.x + 2, 1000);
    c.up(t.x + 2, 1000);
    CHECK(c.scroll == c.maxScroll());
    t = c.thumbRect();
    CHECK(t.y + t.h <= R_SCROLL.y + R_SCROLL.h + 0.01f);
    c.down(R_SCROLL.x + 2, R_SCROLL.y + 2);  // page up on the track
    c.up(R_SCROLL.x + 2, R_SCROLL.y + 2);
    CHECK(c.scroll < c.maxScroll());

    // Minimising from Help comes back to Help.
    click(c, c.minRect());
    click(c, c.minRect());
    CHECK(c.help && !c.mini);
    click(c, R_HELP);
    CHECK(!c.help && c.height() == PANEL_H);
    CHECK(click(c, c.closeRect()) == Action::Close);

    // The "M" fades in and out over one second.
    Controller m;
    CHECK(m.memoryAlpha(5000) == 0 && !m.fading(5000));
    click(m, keys["MS"]);
    CHECK(m.memoryAlpha(6000) == 0 && m.fading(6000));
    CHECK(m.memoryAlpha(6500) > 0.4f && m.memoryAlpha(6500) < 0.6f);
    CHECK(m.memoryAlpha(7000) == 1 && !m.fading(7000));
    click(m, keys["MC"]);
    CHECK(m.memoryAlpha(8000) == 1);
    CHECK(m.memoryAlpha(9000) == 0);

    // Settings file.
    Settings s;
    s.hasPosition = true; s.x = -1200; s.y = 40; s.onTop = true;
    const Settings r = parseSettings(formatSettings(s));
    CHECK(r.hasPosition && r.x == -1200 && r.y == 40 && r.onTop);
    CHECK(!parseSettings("").hasPosition && !parseSettings("x=abc\ny=4\n").hasPosition);
    CHECK(parseSettings("x=1\r\ny=2\r\nontop=1\r\n").onTop);

    std::cout << checks - failures << "/" << checks << " checks passed, " << vectors << " sequences clicked\n";
    return failures ? 1 : 0;
}
