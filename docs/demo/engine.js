// Browser port of src/engine.cpp (which is itself a port of the original oscZenoedited.js).
// A JavaScript value is used like the original: a number, a string, or undefined.
// ECMAScript number formatting is already native here, so jsnum.cpp maps to String/Number/toFixed/toPrecision.
(function (root) {
    'use strict';
    const PI = 3.141592653589793, E = 2.718281828459045, LN10 = 2.302585092994046;
    const MATH_ERROR = 'Math Error';
    const U = -1;
    class TypeError_ extends Error {}

    const truthy = op => op !== 0 && op !== U;
    const le = (a, b) => a !== U && b !== U && a <= b;
    const lt = (a, b) => a !== U && b !== U && a < b;
    const has = (s, part) => s.indexOf(part) !== -1;
    function replaceFirst(s, what, withWhat) {
        const p = s.indexOf(what);
        return p === -1 ? s : s.slice(0, p) + withWhat + s.slice(p + what.length);
    }
    function num(v) {  // Val::num()
        if (typeof v === 'number') return v;
        if (typeof v === 'string') return Number(v);
        return NaN;
    }
    function str(v) {  // Val::str(); jQuery val(undefined) empties the box
        if (typeof v === 'number') return String(v);
        if (typeof v === 'string') return v;
        return '';
    }
    function isBrace(v) { return v === '{'; }
    function jsPow(a, b) {
        if (Number.isNaN(b) || (Math.abs(a) === 1 && !Number.isFinite(b))) return NaN;
        return Math.pow(a, b);
    }
    function extreme(v) { return Math.abs(v) < 0.00000001 || Math.abs(v) > 100000000; }
    function nonZeroRemainder(v, d) { return v % d !== 0; }
    function gammaFn(n) {
        const p = [0.99999999999980993, 676.5203681218851, -1259.1392167224028,
            771.32342877765313, -176.61502916214059, 12.507343278686905,
            -0.13857109526572012, 9.9843695780195716e-6, 1.5056327351493116e-7];
        const g = 7;
        if (n < 0.5) return PI / Math.sin(n * PI) / gammaFn(1 - n);
        n--;
        let x = p[0];
        for (let i = 1; i < g + 2; i++) x += p[i] / (n + i);
        const t = n + g + 0.5;
        return Math.sqrt(2 * PI) * jsPow(t, n + 0.5) * Math.exp(-t) * x;
    }
    function nthroot(x, n) {
        const negate = n % 2 === 1 && x < 0;
        if (negate) x = -x;
        const r = jsPow(x, 1 / n);
        return negate ? -r : r;
    }
    function fmt(v, digits) { return num(v.toFixed(digits)); }
    function fmtPrecision(v, p) { return v.toPrecision(p); }

    class Engine {
        constructor() {
            this.inBox = '0';
            this.inBox1 = '';
            this.opCodeArray = [];
            this.stackArray = [];
            this.openCount = 0;
            this.trigDisplay = '';
            this.displayString = '';
            this.stackVal1 = 1;
            this.stackVal2 = 0;
            this.opCode = 0;
            this.newOpCode = 0;
            this.trig = 0;
            this.stackVal = 0;
            this.memory = 0;
            this.boolClear = true;
            this.deg = true;
            this.memShown = false;
        }
        entry() { return this.inBox; }
        expression() { return this.inBox1; }
        memoryShown() { return this.memShown; }
        setDegrees(on) { this.deg = on; }
        top() { return this.stackArray.length ? this.stackArray[this.stackArray.length - 1] : undefined; }
        topOp() { return this.opCodeArray.length ? this.opCodeArray[this.opCodeArray.length - 1] : U; }
        popStack() { this.stackArray.pop(); }
        popOp() { this.opCodeArray.pop(); }
        braceOnTop() { return this.stackArray.length > 0 && isBrace(this.stackArray[this.stackArray.length - 1]); }
        pendingOps() { return this.opCodeArray.length > 0 && truthy(this.opCodeArray[0]); }
        errorShown() { return has(this.inBox, 'Infinity') || has(this.inBox, MATH_ERROR); }

        press(k) {
            try {
                if (k.length === 1 && ((k >= '0' && k <= '9') || k === '.')) this.numeric(k);
                else if (k === 'Dot') this.numeric('.');
                else if (k === 'Pi') this.constant(PI);
                else if (k === 'E') this.constant(E);
                else if (k === 'Plus' || k === 'Minus' || k === 'Mult' || k === 'Div' || k === '%' || k === 'EXP' ||
                    k === 'YpowX' || k === 'Mod' || k === 'YrootX' || k === 'YlogX' || k === 'Open' || k === 'Close') this.binary(k);
                else if (k === 'MC' || k === 'MR' || k === 'MS' || k === 'M+' || k === 'M-') this.memoryOp(k);
                else if (k === 'Enter' || k === 'Back' || k === 'AllClr') this.command(k);
                else this.unary(k);
            } catch (e) {
                if (!(e instanceof TypeError_)) throw e;
            }
        }

        numeric(key) {
            if (this.errorShown()) return;
            if (this.boolClear) { this.inBox = '0'; this.boolClear = false; }
            const s = this.inBox;
            if (s.length > 8) return;
            const dot = key === '.';
            if (dot && has(s, '.')) {
                if (this.inBox1 !== '') { this.inBox = '0.'; this.inBox1 = ''; }
                return;
            }
            this.displayCheck();
            if (Number(s) !== 0 || s.length > 1 || dot) this.inBox = s + key;
            else this.inBox = key;
            this.stackVal1 = 1;
        }

        constant(v) {
            if (this.errorShown()) return;
            this.displayCheck();
            this.stackVal1 = 1;
            this.boolClear = true;
            this.inBox = String(v);
        }

        binary(k) {
            if (this.errorShown()) return;
            const afterClose = lower => {
                if (this.opCode !== 10) return;
                if (lower || this.braceOnTop()) this.opcodeChange();
                else this.operation();
            };
            if (k === 'Plus' || k === 'Minus') {
                this.stackCheck(k === 'Plus' ? '+' : '-');
                this.newOpCode = k === 'Plus' ? 1 : 2;
                if (this.opCode === 10 && this.braceOnTop()) this.opcodeChange();
                this.operation();
                this.stackVal1 = 0;
            } else if (k === 'Mult') {
                this.stackCheck('*');
                this.newOpCode = 3;
                if (this.opCode === 1 || this.opCode === 2) this.opcodeChange();
                afterClose(lt(this.topOp(), 3));
                this.stackVal1 = 0;
            } else if (k === 'Div') {
                this.stackCheck('/');
                this.newOpCode = 4;
                if (lt(this.opCode, 4) && truthy(this.opCode)) this.opcodeChange();
                afterClose(lt(this.topOp(), 4) || this.stackVal1 === 5);
                this.stackVal1 = 0;
            } else if (k === '%' || k === 'EXP' || k === 'YpowX' || k === 'YrootX') {
                this.stackCheck(k === '%' ? '%' : k === 'EXP' ? 'e+0' : k === 'YpowX' ? '^' : 'yroot');
                this.newOpCode = k === '%' ? 11 : k === 'EXP' ? 9 : k === 'YpowX' ? 6 : 7;
                if (lt(this.opCode, 6) && truthy(this.opCode)) this.opcodeChange();
                afterClose(lt(this.topOp(), 6));
                if (k === 'EXP') { this.stackVal1 = 1; this.stackVal2 = 7; }
                else this.stackVal1 = 0;
            } else if (k === 'Mod') {
                this.stackCheck('mod');
                this.newOpCode = 5;
                if (this.opCode === 1 || this.opCode === 2) this.opcodeChange();
                afterClose(true);
                this.stackVal1 = 0;
            } else if (k === 'YlogX') {
                this.stackCheck('logxBasey');
                this.newOpCode = 8;
                if (this.opCode === 1 || this.opCode === 2) this.opcodeChange();
                afterClose(lt(this.topOp(), 3));
                this.stackVal1 = 0;
            } else if (k === 'Open') {
                this.displayString = this.inBox1 + '(';
                this.newOpCode = 0;
                this.inBox = '0';
                if (this.opCode !== 0) this.opcodeChange();
                this.openCount++;
                this.stackArray.push('{');
                this.stackVal1 = 1;
            } else {  // Close
                if (this.stackVal2 === 6) {
                    this.stackVal = parseFloat(this.inBox);
                    this.displayString = this.inBox1 + this.inBox + ')';
                } else if (this.newOpCode !== 10) {
                    if (this.stackVal1 !== 3) {
                        if (has(this.inBox1, 'e+0') && has(this.inBox, '-')) this.inBox1 = replaceFirst(this.inBox1, 'e+0', 'e');
                        else if (has(this.inBox1, 'e+0')) this.inBox1 = replaceFirst(this.inBox1, 'e+0', 'e+');
                        this.displayString = this.inBox1 + this.inBox + ')';
                    } else this.displayString = this.inBox1 + ')';
                } else this.displayString = this.inBox1 + ')';
                if (this.openCount === 0) return;
                this.openCount--;
                this.newOpCode = 10;
                while (this.pendingOps() || this.openCount > 0) {
                    if (this.braceOnTop()) { this.popStack(); break; }
                    this.binaryOperation();
                    this.stackVal = this.top();
                    if (isBrace(this.stackVal)) { this.popStack(); this.opCode = 0; break; }
                    this.popStack();
                    this.opCode = this.topOp();
                    this.popOp();
                    if (!this.pendingOps() && this.stackArray.length > 0 && !this.braceOnTop()) this.stackVal = this.top();
                }
                this.stackVal2 = 1;
                this.stackVal1 = 5;
            }
            if (truthy(this.opCode)) this.binaryOperation();
            else { this.stackVal = parseFloat(this.inBox); this.boolClear = true; }
            this.opCode = this.newOpCode;
            this.inBox1 = this.displayString;
        }

        memoryOp(k) {
            const x = this.inBox === '' ? 0 : parseFloat(this.inBox);
            if (this.errorShown()) return;
            if (k === 'MS') { this.memory = x; this.memShown = true; }
            else if (k === 'M+') { this.memory = x + this.memory; this.memShown = true; }
            else if (k === 'M-') { this.memory = this.memory - x; this.memShown = true; }
            else if (k === 'MC') { this.memory = 0; this.memShown = false; }
            else { this.inBox = String(this.memory); this.stackVal1 = 1; }
            this.boolClear = true;
        }

        stackCheck(text) {
            if (this.stackVal1 === 2) this.inBox1 = '';
            if (this.stackVal1 === 0) {
                this.opCode = 0;
                const x = this.newOpCode === 5 ? 3 : this.newOpCode === 7 ? 5 : this.newOpCode === 8 ? 9 : 1;
                if (!has(this.inBox1, 'e+')) this.inBox1 = this.inBox1.slice(0, Math.max(0, this.inBox1.length - x));
                this.stackVal2 = 2;
            }
            if (this.stackVal1 === 5 || this.stackVal2 === 2) {
                this.stackVal2 = 0;
                this.displayString = this.inBox1 + text;
            } else {
                if (has(this.inBox1, 'e+0') && has(this.inBox, '-')) this.inBox1 = replaceFirst(this.inBox1, 'e+0', 'e');
                else if (has(this.inBox1, 'e+0')) this.inBox1 = replaceFirst(this.inBox1, 'e+0', 'e+');
                this.displayString = this.inBox1 + this.inBox + text;
            }
        }

        operation() {
            while (this.pendingOps() && truthy(this.opCode)) {
                if (this.opCode === 10) {
                    this.opCode = this.topOp();
                    this.stackVal = this.top();
                    if (this.newOpCode === 1 || this.newOpCode === 2 || le(this.newOpCode, this.opCode)) { this.popOp(); this.popStack(); }
                    else { this.opCode = 0; break; }
                } else if (this.braceOnTop()) {
                    break;
                } else {
                    this.binaryOperation();
                    this.stackVal = this.top();
                    if (isBrace(this.stackVal)) { this.opCode = 0; break; }
                    this.opCode = this.topOp();
                    if (this.newOpCode === 1 || this.newOpCode === 2 || le(this.newOpCode, this.opCode)) { this.popOp(); this.popStack(); }
                    else { this.opCode = 0; break; }
                    if (!this.pendingOps() && this.stackArray.length > 0 && !this.braceOnTop()) this.stackVal = this.top();
                }
            }
        }

        opcodeChange() {
            if (this.opCode !== 10 && this.opCode !== 0) { this.opCodeArray.push(this.opCode); this.stackArray.push(this.stackVal); }
            if (this.opCode === 0) this.stackArray.push(this.stackVal);
            this.opCode = 0;
        }

        stripToLastOpen(useLast) {
            let acc = '';
            for (let i = this.openCount; i >= 0; i--) {
                const p = useLast ? this.displayString.lastIndexOf('(') : this.displayString.indexOf('(');
                if (p !== -1) acc += this.displayString.slice(0, p + 1);
                this.displayString = replaceFirst(this.displayString, acc, '');
            }
            const q = acc.lastIndexOf('(');
            return q === -1 ? '' : acc.slice(0, q);
        }

        displayCheck() {
            if (this.stackVal1 === 2) this.inBox1 = '';
            else if (this.stackVal1 === 3) {
                this.inBox1 = this.inBox1.slice(0, Math.max(0, this.inBox1.length - this.trigDisplay.length));
                this.stackVal2 = 4;
            } else if (this.stackVal1 === 5) {
                this.displayString = this.stripToLastOpen(false);
                this.inBox1 = this.displayString;
                this.stackVal2 = 6;
            }
        }

        binaryOperation() {
            const x2 = parseFloat(this.inBox);
            switch (this.opCode) {
                case 9: this.stackVal = parseFloat(str(this.stackVal)) * jsPow(10, x2); break;
                case 1:
                    if (typeof this.stackVal === 'string') this.stackVal = this.stackVal + String(x2);
                    else this.stackVal = num(this.stackVal) + x2;
                    break;
                case 2: this.stackVal = num(this.stackVal) - x2; break;
                case 3: this.stackVal = num(this.stackVal) * x2; break;
                case 4: this.stackVal = num(this.stackVal) / x2; break;
                case 6: {
                    const before = num(this.stackVal);
                    const r = jsPow(before, x2);
                    this.stackVal = r;
                    if (before === 10 && nonZeroRemainder(r, 10) && extreme(r) && x2 % 1 === 0)
                        this.stackVal = fmtPrecision(r, 7);
                    break;
                }
                case 5: this.stackVal = num(this.stackVal) % x2; break;
                case 7: this.stackVal = nthroot(num(this.stackVal), x2); break;
                case 8: this.stackVal = Math.log(num(this.stackVal)) / Math.log(x2); break;
                case 11: this.stackVal = num(this.stackVal) / 100 * x2; break;
                case 0: this.stackVal = x2; break;
                default: break;
            }
            let ret = this.stackVal;
            if (!extreme(num(ret))) {
                if (typeof ret !== 'number') throw new TypeError_();
                const v = ret;
                if (nonZeroRemainder(Number(v.toFixed(8)), 1)) {
                    for (let i = 1; i < 10; i++) {
                        const a = Number(v.toFixed(i));
                        if (a !== 0 && a / Number(v.toFixed(i + 8)) === 1) {
                            ret = v.toFixed(i);
                            break;
                        }
                    }
                } else ret = v.toFixed(0);
            }
            this.inBox = str(ret);
            this.boolClear = true;
            this.trig = 0;
        }

        displayFunction(name, x) {
            if (this.stackVal2 === 1) {
                this.displayString = this.stripToLastOpen(true);
                this.trigDisplay = name + '(' + x + ')';
            }
            if (this.stackVal2 === 2 || this.stackVal1 === 3) {
                if (this.stackVal2 === 3) { this.trigDisplay = name + '(' + x + ')'; this.stackVal2 = 2; }
                else {
                    this.displayString = replaceFirst(this.displayString, this.trigDisplay, '');
                    this.trigDisplay = name + '(' + this.trigDisplay + ')';
                }
            } else {
                if (this.stackVal2 === 4) this.displayString = '';
                this.trigDisplay = name + '(' + x + ')';
            }
            this.displayString += this.trigDisplay;
        }

        modeText(name, x) { this.displayFunction(name + (this.deg ? 'd' : 'r'), x); }

        unary(k) {
            const x = parseFloat(this.inBox);
            const xs = String(x);
            let ret = undefined;
            if (this.errorShown()) return;
            const rad = this.deg ? x * (PI / 180) : x;
            const inverse = v => Number.isNaN(v) ? MATH_ERROR : (this.deg ? (180 / PI) * v : v);

            if (k === 'InverseSign') { ret = -x; this.trig = 1; this.stackVal2 = 3; }
            else if (k === 'Inverse') { ret = 1 / x; this.displayFunction('reciproc', xs); }
            else if (k === 'Square') { ret = x * x; this.displayFunction('sqr', xs); }
            else if (k === 'SquareRoot') { ret = Math.sqrt(x); this.displayFunction('sqrt', xs); }
            else if (k === 'Cube') { ret = x * x * x; this.displayFunction('cube', xs); }
            else if (k === 'CubeRoot') { ret = nthroot(x, 3); this.displayFunction('cuberoot', xs); }
            else if (k === 'Ln') { ret = Math.log(x); this.displayFunction('ln', xs); }
            else if (k === 'Lg') { ret = Math.log(x) / LN10; this.displayFunction('log', xs); }
            else if (k === 'Exp') { ret = Math.exp(x); this.displayFunction('powe', xs); }
            else if (k === 'Sin') {
                const a = Number(rad.toFixed(8));
                if (Number.isFinite(rad) && Number((a % PI).toFixed(8)) === 0) ret = '0';
                else ret = Math.sin(rad);
                this.modeText('sin', xs); this.trig = 1;
            } else if (k === 'Cosin') {
                const a = Number(rad.toFixed(8));
                ret = Math.cos(rad);
                if (a % Number((PI / 2).toFixed(8)) === 0 && Number((a / (PI / 2)).toFixed(8)) % 2 !== 0) ret = '0';
                this.modeText('cos', xs); this.trig = 1;
            } else if (k === 'Tg') {
                if (rad % (PI / 2) === 0) ret = (rad / (PI / 2)) % 2 === 0 ? '0' : MATH_ERROR;
                else ret = Math.tan(rad);
                this.modeText('tan', xs); this.trig = 1;
            } else if (k === 'Fact') {
                if (x > 170) ret = 'Infinity';
                else if (x === 1 || x === 0) ret = 1;
                else if (x < 0) ret = MATH_ERROR;
                else if (x % 1 !== 0) ret = gammaFn(x + 1);
                else {
                    let f = 1;
                    for (let i = 2; i <= x; i++) f = i * f;
                    ret = f;
                }
                this.displayFunction('fact', xs);
            } else if (k === '10X') {
                const r = jsPow(10, x);
                ret = r;
                if (nonZeroRemainder(r, 10) && extreme(r) && x % 1 === 0) ret = fmtPrecision(r, 7);
                this.displayFunction('powten', xs);
            } else if (k === 'AsinH') { ret = Math.log(x + Math.sqrt(x * x + 1)); this.modeText('sinh-1', xs); }
            else if (k === 'AcosH') { ret = Math.log(x + Math.sqrt(x + 1) * Math.sqrt(x - 1)); this.modeText('cosh-1', xs); }
            else if (k === 'AtanH') { ret = 0.5 * (Math.log(1 + x) - Math.log(1 - x)); this.modeText('tanh-1', xs); }
            else if (k === 'Abs') { ret = Math.abs(x); this.displayFunction('abs', xs); }
            else if (k === 'LogBase2') { ret = Math.log(x) / Math.log(2); this.displayFunction('logXbase2', xs); }
            else if (k === 'Asin') { ret = inverse(Math.asin(x)); this.modeText('asin', xs); this.trig = 1; }
            else if (k === 'Acos') { ret = inverse(Math.acos(x)); this.modeText('acos', xs); this.trig = 1; }
            else if (k === 'Atan') { ret = inverse(Math.atan(x)); this.modeText('atan', xs); this.trig = 1; }
            else if (k === 'SinH') { ret = (jsPow(E, x) - jsPow(E, -x)) / 2; this.modeText('sinh', xs); }
            else if (k === 'CosinH') { ret = (jsPow(E, x) + jsPow(E, -x)) / 2; this.modeText('cosh', xs); }
            else if (k === 'TgH') {
                ret = (jsPow(E, x) - jsPow(E, -x)) / (jsPow(E, x) + jsPow(E, -x));
                this.modeText('tanh', xs);
            }

            if (this.stackVal2 === 1) this.stackVal = ret;
            if (this.stackVal2 !== 3) this.stackVal2 = 2;
            this.stackVal1 = 3;
            this.boolClear = true;

            const special = (ret !== undefined && num(ret) === 0) ||
                (typeof ret === 'string' && (ret === MATH_ERROR || ret === 'Infinity')) ||
                (typeof ret === 'number' && ret === Infinity);
            if (!special && !(extreme(num(ret)) && this.trig !== 1)) {
                if (typeof ret !== 'number') throw new TypeError_();
                const v = ret;
                if (nonZeroRemainder(Number(v.toFixed(8)), 1)) {
                    for (let i = 1; i < 10; i++) {
                        const a = Number(v.toFixed(i));
                        if (a !== 0 && a / Number(v.toFixed(i + 8)) === 1) {
                            ret = v.toFixed(i);
                            break;
                        }
                    }
                } else ret = v.toFixed(0);
            }
            if (ret !== undefined && num(ret) === 0) ret = 0;
            this.inBox = str(ret);
            this.trig = 0;
            this.inBox1 = this.displayString;
        }

        command(k) {
            let strInput = this.inBox;
            if (k === 'Enter') {
                if (this.errorShown()) return;
                while (truthy(this.opCode) || this.pendingOps()) {
                    if (this.braceOnTop()) this.popStack();
                    this.binaryOperation();
                    this.stackVal = this.top();
                    this.opCode = this.topOp();
                    this.popStack();
                    this.popOp();
                }
                this.opCode = 0;
                this.displayString = '';
                this.trigDisplay = '';
                this.stackVal = 0;
                this.openCount = 0;
                if (this.stackVal1 !== 2) {
                    if ((this.stackVal1 === 3 || this.stackVal2 === 1) && this.stackVal2 !== 3) strInput = '';
                    if (this.newOpCode === 9) {
                        if (has(strInput, '-')) {
                            const p = this.inBox1.lastIndexOf('+');
                            this.inBox1 = this.inBox1.slice(0, p === -1 ? 0 : p);
                        } else this.inBox1 = replaceFirst(this.inBox1, 'e+0', 'e+');
                    }
                    this.inBox1 += strInput;
                }
                this.stackVal1 = 2;
                this.newOpCode = 0;
                this.stackVal2 = 0;
                this.stackArray = [];
                this.opCodeArray = [];
            } else if (k === 'Back') {
                if (this.stackVal1 !== 1 && this.stackVal2 !== 3) return;
                if (strInput.length > 1) {
                    if (this.errorShown()) return;
                    this.inBox = strInput.slice(0, strInput.length - 1);
                    if (this.inBox === '-') this.inBox = '0';
                } else this.inBox = '0';
            } else {  // AllClr
                this.inBox = '0';
                this.inBox1 = '';
                this.displayString = '';
                this.trigDisplay = '';
                this.stackArray = [];
                this.opCodeArray = [];
                this.openCount = 0;
                this.stackVal = 0;
                this.stackVal1 = 1;
                this.stackVal2 = this.newOpCode = this.opCode = 0;
            }
        }
    }

    root.CalcEngine = Engine;
    if (typeof module !== 'undefined' && module.exports) module.exports = { Engine };
})(typeof window !== 'undefined' ? window : globalThis);
