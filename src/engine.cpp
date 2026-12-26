#include "engine.h"
#include "jsnum.h"
#include <cmath>
#include <limits>
// Chrome's maths routines (LLVM libc), so the last digit matches on any Windows runtime.
#define LIBC_NAMESPACE scmath
#include "llvm_math.h"

namespace {
namespace m = scmath::shared;
const double PI = 3.141592653589793, E = 2.718281828459045, LN10 = 2.302585092994046;
const double INF = std::numeric_limits<double>::infinity();
const double NOTNUM = std::numeric_limits<double>::quiet_NaN();
const char* const MATH_ERROR = "Math Error";
struct TypeError {};  // the original throws here and leaves its state half updated

// ECMAScript differs from C for a NaN exponent and for (+-1) ** Infinity.
double jsPow(double a, double b) {
    if (std::isnan(b) || (std::fabs(a) == 1 && std::isinf(b))) return NOTNUM;
    return m::pow(a, b);
}
bool extreme(double v) { return std::fabs(v) < 0.00000001 || std::fabs(v) > 100000000; }
bool nonZeroRemainder(double v, double d) { return std::fmod(v, d) != 0; }  // NaN != 0 is true
std::string replaceFirst(std::string s, const std::string& what, const std::string& with) {
    size_t p = s.find(what);
    if (p != std::string::npos) s.replace(p, what.size(), with);
    return s;
}
bool has(const std::string& s, const char* part) { return s.find(part) != std::string::npos; }

double gammaFn(double n) {
    static const double p[] = {0.99999999999980993, 676.5203681218851, -1259.1392167224028,
        771.32342877765313, -176.61502916214059, 12.507343278686905, -0.13857109526572012,
        9.9843695780195716e-6, 1.5056327351493116e-7};
    const int g = 7;
    if (n < 0.5) return PI / m::sin(n * PI) / gammaFn(1 - n);
    n--;
    double x = p[0];
    for (int i = 1; i < g + 2; i++) x += p[i] / (n + i);
    double t = n + g + 0.5;
    return std::sqrt(2 * PI) * jsPow(t, n + 0.5) * m::exp(-t) * x;
}
double nthroot(double x, double n) {
    bool negate = std::fmod(n, 2) == 1 && x < 0;
    if (negate) x = -x;
    double r = jsPow(x, 1 / n);
    return negate ? -r : r;
}
}  // namespace

double Engine::Val::num() const {
    if (type == Num) return n;
    return type == Str ? js::toNumber(s) : NOTNUM;
}
std::string Engine::Val::str() const {
    if (type == Num) return js::toString(n);
    return type == Str ? s : "";  // jQuery val(undefined) empties the box
}

Engine::Engine() = default;
bool Engine::errorShown() const { return has(inBox, "Infinity") || has(inBox, MATH_ERROR); }

void Engine::press(const std::string& k) {
    try {
        if (k.size() == 1 && ((k[0] >= '0' && k[0] <= '9') || k[0] == '.')) numeric(k);
        else if (k == "Dot") numeric(".");
        else if (k == "Pi") constant(PI);
        else if (k == "E") constant(E);
        else if (k == "Plus" || k == "Minus" || k == "Mult" || k == "Div" || k == "%" || k == "EXP" ||
                 k == "YpowX" || k == "Mod" || k == "YrootX" || k == "YlogX" || k == "Open" || k == "Close")
            binary(k);
        else if (k == "MC" || k == "MR" || k == "MS" || k == "M+" || k == "M-") memoryOp(k);
        else if (k == "Enter" || k == "Back" || k == "AllClr") command(k);
        else unary(k);
    } catch (const TypeError&) {
    }
}

void Engine::numeric(const std::string& key) {
    if (errorShown()) return;
    if (boolClear) { inBox = "0"; boolClear = false; }
    const std::string str = inBox;
    if (str.size() > 8) return;
    const bool dot = key == ".";
    if (dot && has(str, ".")) {
        if (!inBox1.empty()) { inBox = "0."; inBox1.clear(); }
        return;
    }
    displayCheck();
    if (js::toNumber(str) != 0 || str.size() > 1 || dot) inBox = str + key;
    else inBox = key;
    stackVal1 = 1;
}

void Engine::constant(double v) {
    if (errorShown()) return;
    displayCheck();
    stackVal1 = 1;
    boolClear = true;
    inBox = js::toString(v);
}

void Engine::binary(const std::string& k) {
    if (errorShown()) return;
    // Shared tail of most operators once a ")" result is pending (opCode 10).
    auto afterClose = [&](bool lower) {
        if (opCode != 10) return;
        if (lower || braceOnTop()) opcodeChange();
        else operation();
    };
    if (k == "Plus" || k == "Minus") {
        stackCheck(k == "Plus" ? "+" : "-");
        newOpCode = k == "Plus" ? 1 : 2;
        if (opCode == 10 && braceOnTop()) opcodeChange();
        operation();
        stackVal1 = 0;
    } else if (k == "Mult") {
        stackCheck("*");
        newOpCode = 3;
        if (opCode == 1 || opCode == 2) opcodeChange();
        afterClose(lt(topOp(), 3));
        stackVal1 = 0;
    } else if (k == "Div") {
        stackCheck("/");
        newOpCode = 4;
        if (lt(opCode, 4) && truthy(opCode)) opcodeChange();
        afterClose(lt(topOp(), 4) || stackVal1 == 5);
        stackVal1 = 0;
    } else if (k == "%" || k == "EXP" || k == "YpowX" || k == "YrootX") {
        stackCheck(k == "%" ? "%" : k == "EXP" ? "e+0" : k == "YpowX" ? "^" : "yroot");
        newOpCode = k == "%" ? 11 : k == "EXP" ? 9 : k == "YpowX" ? 6 : 7;
        if (lt(opCode, 6) && truthy(opCode)) opcodeChange();
        afterClose(lt(topOp(), 6));
        if (k == "EXP") { stackVal1 = 1; stackVal2 = 7; }
        else stackVal1 = 0;
    } else if (k == "Mod") {
        stackCheck("mod");
        newOpCode = 5;
        if (opCode == 1 || opCode == 2) opcodeChange();
        afterClose(true);  // original condition "== 1 || 2" is always true
        stackVal1 = 0;
    } else if (k == "YlogX") {
        stackCheck("logxBasey");
        newOpCode = 8;
        if (opCode == 1 || opCode == 2) opcodeChange();
        afterClose(lt(topOp(), 3));
        stackVal1 = 0;
    } else if (k == "Open") {
        displayString = inBox1 + "(";
        newOpCode = 0;
        inBox = "0";
        if (opCode != 0) opcodeChange();
        openCount++;
        stackArray.push_back(Val("{"));
        stackVal1 = 1;
    } else {  // Close
        if (stackVal2 == 6) {
            stackVal = Val(js::parseFloat(inBox));
            displayString = inBox1 + inBox + ")";
        } else if (newOpCode != 10) {
            if (stackVal1 != 3) {
                if (has(inBox1, "e+0") && has(inBox, "-")) inBox1 = replaceFirst(inBox1, "e+0", "e");
                else if (has(inBox1, "e+0")) inBox1 = replaceFirst(inBox1, "e+0", "e+");
                displayString = inBox1 + inBox + ")";
            } else displayString = inBox1 + ")";
        } else displayString = inBox1 + ")";
        if (openCount == 0) return;
        openCount--;
        newOpCode = 10;
        while (pendingOps() || openCount > 0) {
            if (braceOnTop()) { popStack(); break; }
            binaryOperation();
            stackVal = top();
            if (stackVal.isBrace()) { popStack(); opCode = 0; break; }
            popStack();
            opCode = topOp();
            popOp();
            if (!pendingOps() && !stackArray.empty() && !braceOnTop()) stackVal = top();
        }
        stackVal2 = 1;
        stackVal1 = 5;
    }
    if (truthy(opCode)) binaryOperation();
    else { stackVal = Val(js::parseFloat(inBox)); boolClear = true; }
    opCode = newOpCode;
    inBox1 = displayString;
}

void Engine::memoryOp(const std::string& k) {
    const double x = inBox.empty() ? 0 : js::parseFloat(inBox);
    if (errorShown()) return;
    if (k == "MS") { memory = x; memShown = true; }
    else if (k == "M+") { memory = x + memory; memShown = true; }
    else if (k == "M-") { memory = memory - x; memShown = true; }
    else if (k == "MC") { memory = 0; memShown = false; }
    else { inBox = js::toString(memory); stackVal1 = 1; }
    boolClear = true;
}

void Engine::stackCheck(const std::string& text) {
    if (stackVal1 == 2) inBox1.clear();
    if (stackVal1 == 0) {
        opCode = 0;
        size_t x = newOpCode == 5 ? 3 : newOpCode == 7 ? 5 : newOpCode == 8 ? 9 : 1;
        if (!has(inBox1, "e+")) inBox1 = inBox1.substr(0, inBox1.size() > x ? inBox1.size() - x : 0);
        stackVal2 = 2;
    }
    if (stackVal1 == 5 || stackVal2 == 2) {
        stackVal2 = 0;
        displayString = inBox1 + text;
    } else {
        if (has(inBox1, "e+0") && has(inBox, "-")) inBox1 = replaceFirst(inBox1, "e+0", "e");
        else if (has(inBox1, "e+0")) inBox1 = replaceFirst(inBox1, "e+0", "e+");
        displayString = inBox1 + inBox + text;
    }
}

void Engine::operation() {
    while (pendingOps() && truthy(opCode)) {
        if (opCode == 10) {
            opCode = topOp();
            stackVal = top();
            if (newOpCode == 1 || newOpCode == 2 || le(newOpCode, opCode)) { popOp(); popStack(); }
            else { opCode = 0; break; }
        } else if (braceOnTop()) {
            break;
        } else {
            binaryOperation();
            stackVal = top();
            if (stackVal.isBrace()) { opCode = 0; break; }
            opCode = topOp();
            if (newOpCode == 1 || newOpCode == 2 || le(newOpCode, opCode)) { popOp(); popStack(); }
            else { opCode = 0; break; }
            if (!pendingOps() && !stackArray.empty() && !braceOnTop()) stackVal = top();
        }
    }
}

void Engine::opcodeChange() {
    if (opCode != 10 && opCode != 0) { opCodeArray.push_back(opCode); stackArray.push_back(stackVal); }
    if (opCode == 0) stackArray.push_back(stackVal);
    opCode = 0;
}

std::string Engine::stripToLastOpen(bool useLast) {
    std::string acc;
    for (int i = openCount; i >= 0; i--) {
        size_t p = useLast ? displayString.rfind('(') : displayString.find('(');
        if (p != std::string::npos) acc += displayString.substr(0, p + 1);
        displayString = replaceFirst(displayString, acc, "");
    }
    size_t q = acc.rfind('(');
    return q == std::string::npos ? "" : acc.substr(0, q);
}

void Engine::displayCheck() {
    if (stackVal1 == 2) inBox1.clear();
    else if (stackVal1 == 3) {
        inBox1 = inBox1.substr(0, inBox1.size() > trigDisplay.size() ? inBox1.size() - trigDisplay.size() : 0);
        stackVal2 = 4;
    } else if (stackVal1 == 5) {
        displayString = stripToLastOpen(false);
        inBox1 = displayString;
        stackVal2 = 6;
    }
}

void Engine::binaryOperation() {
    const double x2 = js::parseFloat(inBox);
    switch (opCode) {
    case 9: stackVal = Val(js::parseFloat(stackVal.str()) * jsPow(10, x2)); break;
    case 1:  // "+=" concatenates when the left side is a string
        if (stackVal.type == Val::Str) stackVal = Val(stackVal.s + js::toString(x2));
        else stackVal = Val(stackVal.num() + x2);
        break;
    case 2: stackVal = Val(stackVal.num() - x2); break;
    case 3: stackVal = Val(stackVal.num() * x2); break;
    case 4: stackVal = Val(stackVal.num() / x2); break;
    case 6: {
        const double before = stackVal.num();
        const double r = jsPow(before, x2);
        stackVal = Val(r);
        if (before == 10 && nonZeroRemainder(r, 10) && extreme(r) && std::fmod(x2, 1) == 0)
            stackVal = Val(js::toPrecision(r, 7));
        break;
    }
    case 5: stackVal = Val(std::fmod(stackVal.num(), x2)); break;
    case 7: stackVal = Val(nthroot(stackVal.num(), x2)); break;
    case 8: stackVal = Val(m::log(stackVal.num()) / m::log(x2)); break;
    case 11: stackVal = Val(stackVal.num() / 100 * x2); break;
    case 0: stackVal = Val(x2); break;
    default: break;
    }
    Val ret = stackVal;
    if (!extreme(ret.num())) {
        if (ret.type != Val::Num) throw TypeError{};
        const double v = ret.n;
        if (nonZeroRemainder(js::toNumber(js::toFixed(v, 8)), 1)) {
            for (int i = 1; i < 10; i++) {
                const double a = js::toNumber(js::toFixed(v, i));
                if (a != 0 && a / js::toNumber(js::toFixed(v, i + 8)) == 1) {
                    ret = Val(js::toFixed(v, i));
                    break;
                }
            }
        } else ret = Val(js::toFixed(v, 0));
    }
    inBox = ret.str();
    boolClear = true;
    trig = 0;
}

void Engine::displayFunction(const std::string& name, const std::string& x) {
    if (stackVal2 == 1) {
        displayString = stripToLastOpen(true);
        trigDisplay = name + "(" + x + ")";
    }
    if (stackVal2 == 2 || stackVal1 == 3) {
        if (stackVal2 == 3) { trigDisplay = name + "(" + x + ")"; stackVal2 = 2; }
        else {
            displayString = replaceFirst(displayString, trigDisplay, "");
            trigDisplay = name + "(" + trigDisplay + ")";
        }
    } else {
        if (stackVal2 == 4) displayString.clear();
        trigDisplay = name + "(" + x + ")";
    }
    displayString += trigDisplay;
}

void Engine::modeText(const std::string& name, const std::string& x) {
    displayFunction(name + (deg ? "d" : "r"), x);
}

void Engine::unary(const std::string& k) {
    const double x = js::parseFloat(inBox);
    const std::string xs = js::toString(x);
    Val ret = Val::undef();
    if (errorShown()) return;
    const double rad = deg ? x * (PI / 180) : x;
    auto inverse = [&](double v) { return std::isnan(v) ? Val(MATH_ERROR) : Val(deg ? (180 / PI) * v : v); };

    if (k == "InverseSign") { ret = Val(-x); trig = 1; stackVal2 = 3; }
    else if (k == "Inverse") { ret = Val(1 / x); displayFunction("reciproc", xs); }
    else if (k == "Square") { ret = Val(x * x); displayFunction("sqr", xs); }
    else if (k == "SquareRoot") { ret = Val(std::sqrt(x)); displayFunction("sqrt", xs); }
    else if (k == "Cube") { ret = Val(x * x * x); displayFunction("cube", xs); }
    else if (k == "CubeRoot") { ret = Val(nthroot(x, 3)); displayFunction("cuberoot", xs); }
    else if (k == "Ln") { ret = Val(m::log(x)); displayFunction("ln", xs); }
    else if (k == "Lg") { ret = Val(m::log(x) / LN10); displayFunction("log", xs); }
    else if (k == "Exp") { ret = Val(m::exp(x)); displayFunction("powe", xs); }
    else if (k == "Sin") {
        if (std::isfinite(rad) && js::toNumber(js::toFixed(std::fmod(js::toNumber(js::toFixed(rad, 8)), PI), 8)) == 0)
            ret = Val("0");
        else ret = Val(m::sin(rad));
        modeText("sin", xs); trig = 1;
    } else if (k == "Cosin") {
        const double a = js::toNumber(js::toFixed(rad, 8));
        ret = Val(m::cos(rad));
        if (std::fmod(a, js::toNumber(js::toFixed(PI / 2, 8))) == 0 &&
            std::fmod(js::toNumber(js::toFixed(a / (PI / 2), 8)), 2) != 0)
            ret = Val("0");
        modeText("cos", xs); trig = 1;
    } else if (k == "Tg") {
        if (std::fmod(rad, PI / 2) == 0)
            ret = std::fmod(rad / (PI / 2), 2) == 0 ? Val("0") : Val(MATH_ERROR);
        else ret = Val(m::tan(rad));
        modeText("tan", xs); trig = 1;
    }
    else if (k == "Fact") {
        if (x > 170) ret = Val("Infinity");
        else if (x == 1 || x == 0) ret = Val(1.0);
        else if (x < 0) ret = Val(MATH_ERROR);
        else if (std::fmod(x, 1) != 0) ret = Val(gammaFn(x + 1));
        else {
            double f = 1;
            for (int i = 2; i <= (int)x; i++) f = i * f;
            ret = Val(f);
        }
        displayFunction("fact", xs);
    } else if (k == "10X") {
        const double r = jsPow(10, x);
        ret = Val(r);
        if (nonZeroRemainder(r, 10) && extreme(r) && std::fmod(x, 1) == 0) ret = Val(js::toPrecision(r, 7));
        displayFunction("powten", xs);
    }
    else if (k == "AsinH") { ret = Val(m::log(x + std::sqrt(x * x + 1))); modeText("sinh-1", xs); }
    else if (k == "AcosH") { ret = Val(m::log(x + std::sqrt(x + 1) * std::sqrt(x - 1))); modeText("cosh-1", xs); }
    else if (k == "AtanH") { ret = Val(0.5 * (m::log(1 + x) - m::log(1 - x))); modeText("tanh-1", xs); }
    else if (k == "Abs") { ret = Val(std::fabs(x)); displayFunction("abs", xs); }
    else if (k == "LogBase2") { ret = Val(m::log(x) / m::log(2.0)); displayFunction("logXbase2", xs); }
    else if (k == "Asin") { ret = inverse(m::asin(x)); modeText("asin", xs); trig = 1; }
    else if (k == "Acos") { ret = inverse(m::acos(x)); modeText("acos", xs); trig = 1; }
    else if (k == "Atan") { ret = inverse(m::atan(x)); modeText("atan", xs); trig = 1; }
    else if (k == "SinH") { ret = Val((jsPow(E, x) - jsPow(E, -x)) / 2); modeText("sinh", xs); }
    else if (k == "CosinH") { ret = Val((jsPow(E, x) + jsPow(E, -x)) / 2); modeText("cosh", xs); }
    else if (k == "TgH") {
        ret = Val((jsPow(E, x) - jsPow(E, -x)) / (jsPow(E, x) + jsPow(E, -x)));
        modeText("tanh", xs);
    }

    if (stackVal2 == 1) stackVal = ret;
    if (stackVal2 != 3) stackVal2 = 2;
    stackVal1 = 3;
    boolClear = true;

    const bool special = (ret.type != Val::Undef && ret.num() == 0) ||
                         (ret.type == Val::Str && (ret.s == MATH_ERROR || ret.s == "Infinity")) ||
                         (ret.type == Val::Num && ret.n == INF);
    if (!special && !(extreme(ret.num()) && trig != 1)) {
        if (ret.type != Val::Num) throw TypeError{};
        const double v = ret.n;
        if (nonZeroRemainder(js::toNumber(js::toFixed(v, 8)), 1)) {
            for (int i = 1; i < 10; i++) {
                const double a = js::toNumber(js::toFixed(v, i));
                if (a != 0 && a / js::toNumber(js::toFixed(v, i + 8)) == 1) {
                    ret = Val(js::toFixed(v, i));
                    break;
                }
            }
        } else ret = Val(js::toFixed(v, 0));
    }
    if (ret.type != Val::Undef && ret.num() == 0) ret = Val(0.0);
    inBox = ret.str();
    trig = 0;
    inBox1 = displayString;
}

void Engine::command(const std::string& k) {
    std::string strInput = inBox;
    if (k == "Enter") {
        if (errorShown()) return;
        while (truthy(opCode) || pendingOps()) {
            if (braceOnTop()) popStack();
            binaryOperation();
            stackVal = top();
            opCode = topOp();
            popStack();
            popOp();
        }
        opCode = 0;
        displayString.clear();
        trigDisplay.clear();
        stackVal = Val(0.0);
        openCount = 0;
        if (stackVal1 != 2) {
            if ((stackVal1 == 3 || stackVal2 == 1) && stackVal2 != 3) strInput.clear();
            if (newOpCode == 9) {
                if (has(strInput, "-")) {
                    size_t p = inBox1.rfind('+');
                    inBox1 = inBox1.substr(0, p == std::string::npos ? 0 : p);
                } else inBox1 = replaceFirst(inBox1, "e+0", "e+");
            }
            inBox1 += strInput;
        }
        stackVal1 = 2;
        newOpCode = 0;
        stackVal2 = 0;
        stackArray.clear();
        opCodeArray.clear();
    } else if (k == "Back") {
        if (stackVal1 != 1 && stackVal2 != 3) return;
        if (strInput.size() > 1) {
            if (errorShown()) return;
            inBox = strInput.substr(0, strInput.size() - 1);
            if (inBox == "-") inBox = "0";
        } else inBox = "0";
    } else {  // AllClr: memory and boolClear are deliberately left alone
        inBox = "0";
        inBox1.clear();
        displayString.clear();
        trigDisplay.clear();
        stackArray.clear();
        opCodeArray.clear();
        openCount = 0;
        stackVal = Val(0.0);
        stackVal1 = 1;
        stackVal2 = newOpCode = opCode = 0;
    }
}
