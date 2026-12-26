#include "jsnum.h"
#include <charconv>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <vector>
namespace js {
static const double NaN = std::numeric_limits<double>::quiet_NaN();

// Adds one to a string of decimal digits; returns true on carry out.
static bool increment(std::string& d) {
    for (size_t i = d.size(); i-- > 0;) {
        if (d[i] != '9') { ++d[i]; return false; }
        d[i] = '0';
    }
    d.insert(d.begin(), '1');
    return true;
}

std::string toString(double v) {
    if (std::isnan(v)) return "NaN";
    if (v == 0) return "0";
    if (std::isinf(v)) return v < 0 ? "-Infinity" : "Infinity";
    char buf[48];
    auto r = std::to_chars(buf, buf + sizeof buf, std::fabs(v), std::chars_format::scientific);
    std::string s(buf, r.ptr), digits;
    size_t e = s.find('e');
    for (size_t i = 0; i < e; ++i) if (s[i] != '.') digits += s[i];
    int k = (int)digits.size(), n = std::atoi(s.c_str() + e + 1) + 1;
    std::string out;
    if (k <= n && n <= 21) out = digits + std::string(n - k, '0');
    else if (0 < n && n <= 21) out = digits.substr(0, n) + "." + digits.substr(n);
    else if (-6 < n && n <= 0) out = "0." + std::string(-n, '0') + digits;
    else {
        out = digits.substr(0, 1);
        if (k > 1) out += "." + digits.substr(1);
        out += std::string("e") + (n - 1 < 0 ? "-" : "+") + std::to_string(std::abs(n - 1));
    }
    return v < 0 ? "-" + out : out;
}

std::string toFixed(double v, int f) {
    if (!std::isfinite(v) || std::fabs(v) >= 1e21) return toString(v);
    std::vector<char> buf(1500);
    std::snprintf(buf.data(), buf.size(), "%.1100f", std::fabs(v));   // exact expansion
    std::string s(buf.data());
    size_t dot = s.find('.');
    std::string digits = s.substr(0, dot) + s.substr(dot + 1, f);
    size_t intLen = dot;
    if (s[dot + 1 + f] >= '5' && increment(digits)) ++intLen;
    std::string out = digits.substr(0, intLen);
    if (f > 0) out += "." + digits.substr(intLen);
    return v < 0 ? "-" + out : out;
}

std::string toPrecision(double v, int p) {
    if (!std::isfinite(v)) return toString(v);
    std::string digits(p, '0');
    int e = 0;
    if (v != 0) {
        std::vector<char> buf(1500);
        std::snprintf(buf.data(), buf.size(), "%.1100e", std::fabs(v));
        std::string s(buf.data());
        size_t ep = s.find('e');
        e = std::atoi(s.c_str() + ep + 1);
        std::string all = s.substr(0, 1) + s.substr(2, ep - 2);
        digits = all.substr(0, p);
        if (all[p] >= '5' && increment(digits)) { digits.resize(p); ++e; }
    }
    std::string out;
    if (e < -6 || e >= p) {
        out = digits.substr(0, 1);
        if (p > 1) out += "." + digits.substr(1);
        out += std::string("e") + (e < 0 ? "-" : "+") + std::to_string(std::abs(e));
    } else if (e == p - 1) out = digits;
    else if (e >= 0) out = digits.substr(0, e + 1) + "." + digits.substr(e + 1);
    else out = "0." + std::string(-(e + 1), '0') + digits;
    return v < 0 ? "-" + out : out;
}

// Length of the leading decimal literal in s starting at i (0 if none).
static size_t literal(const std::string& s, size_t i, double& value) {
    size_t p = i;
    if (p < s.size() && (s[p] == '+' || s[p] == '-')) ++p;
    if (s.compare(p, 8, "Infinity") == 0) {
        value = (s[i] == '-' ? -1 : 1) * std::numeric_limits<double>::infinity();
        return p + 8 - i;
    }
    auto digit = [&](size_t q) { return q < s.size() && s[q] >= '0' && s[q] <= '9'; };
    size_t n = 0;
    while (digit(p)) { ++p; ++n; }
    if (p < s.size() && s[p] == '.') { ++p; while (digit(p)) { ++p; ++n; } }
    if (!n) return 0;
    if (p < s.size() && (s[p] == 'e' || s[p] == 'E')) {
        size_t q = p + 1;
        if (q < s.size() && (s[q] == '+' || s[q] == '-')) ++q;
        if (digit(q)) { while (digit(q)) ++q; p = q; }
    }
    value = std::strtod(s.substr(i, p - i).c_str(), nullptr);
    return p - i;
}

double parseFloat(const std::string& s) {
    size_t i = s.find_first_not_of(" \t\r\n");
    double v;
    return (i != std::string::npos && literal(s, i, v)) ? v : NaN;
}

double toNumber(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return 0;
    std::string t = s.substr(a, s.find_last_not_of(" \t\r\n") - a + 1);
    double v;
    return literal(t, 0, v) == t.size() ? v : NaN;
}
}
