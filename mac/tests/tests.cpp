// Usage: tests <vectors.tsv>   columns: keys, display, expression, memory flag (0/1)
#include "../src/engine.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
int main(int argc, char** argv) {
    std::ifstream in(argc > 1 ? argv[1] : "tests/vectors.tsv");
    if (!in) { std::cerr << "cannot open vector file\n"; return 2; }
    std::string line;
    int total = 0, failed = 0;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        std::vector<std::string> f;
        for (size_t a = 0;;) {
            size_t b = line.find('|', a);
            f.push_back(line.substr(a, b == std::string::npos ? b : b - a));
            if (b == std::string::npos) break;
            a = b + 1;
        }
        if (f.size() != 4) continue;
        Engine e;
        std::istringstream keys(f[0]);
        for (std::string k; keys >> k;) {
            if (k == "rad") e.setDegrees(false);
            else if (k == "deg") e.setDegrees(true);
            else e.press(k);
        }
        total++;
        if (e.entry() != f[1] || e.expression() != f[2] || e.memoryShown() != (f[3] == "1")) {
            if (++failed <= 15)
                std::cout << "FAIL " << f[0] << "\n  want " << f[1] << " | " << f[2]
                          << "\n  got  " << e.entry() << " | " << e.expression() << "\n";
        }
    }
    std::cout << total - failed << "/" << total << " passed\n";
    return failed ? 1 : 0;
}
