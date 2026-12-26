// Port of oscZenoedited.js. No UI code. Names follow the original so the two can be read side by side.
#pragma once
#include <string>
#include <vector>

class Engine {
public:
    Engine();
    // key is the element id without "keyPad_" / "keyPad_btn", e.g. "7", "Plus", "Sin", "MS", "EXP", "%".
    void press(const std::string& key);
    void setDegrees(bool on) { deg = on; }

    const std::string& entry() const { return inBox; }        // lower display
    const std::string& expression() const { return inBox1; }  // upper display
    bool memoryShown() const { return memShown; }

private:
    // A JavaScript value: the original mixes numbers, strings and undefined.
    struct Val {
        enum Type { Undef, Num, Str } type = Num;
        double n = 0;
        std::string s;
        Val() = default;
        Val(double v) : n(v) {}
        Val(const std::string& v) : type(Str), s(v) {}
        Val(const char* v) : type(Str), s(v) {}
        static Val undef() { Val v; v.type = Undef; return v; }
        double num() const;
        std::string str() const;
        bool isBrace() const { return type == Str && s == "{"; }
    };
    static constexpr int U = -1;  // "undefined" opcode
    static bool truthy(int op) { return op != 0 && op != U; }
    static bool le(int a, int b) { return a != U && b != U && a <= b; }
    static bool lt(int a, int b) { return a != U && b != U && a < b; }

    std::string inBox = "0", inBox1;
    std::vector<int> opCodeArray;
    std::vector<Val> stackArray;
    int openCount = 0;  // openArray only ever holds "{"
    std::string trigDisplay, displayString;
    int stackVal1 = 1, stackVal2 = 0, opCode = 0, newOpCode = 0, trig = 0;
    Val stackVal;
    double memory = 0;
    bool boolClear = true, deg = true, memShown = false;

    Val top() const { return stackArray.empty() ? Val::undef() : stackArray.back(); }
    int topOp() const { return opCodeArray.empty() ? U : opCodeArray.back(); }
    void popStack() { if (!stackArray.empty()) stackArray.pop_back(); }
    void popOp() { if (!opCodeArray.empty()) opCodeArray.pop_back(); }
    bool braceOnTop() const { return !stackArray.empty() && stackArray.back().isBrace(); }
    bool pendingOps() const { return !opCodeArray.empty() && truthy(opCodeArray[0]); }
    bool errorShown() const;

    void numeric(const std::string& key);
    void constant(double v);
    void binary(const std::string& key);
    void memoryOp(const std::string& key);
    void unary(const std::string& key);
    void command(const std::string& key);
    void stackCheck(const std::string& text);
    void operation();
    void opcodeChange();
    void displayCheck();
    void binaryOperation();
    std::string stripToLastOpen(bool useLast);
    void displayFunction(const std::string& name, const std::string& x);
    void modeText(const std::string& name, const std::string& x);
};
