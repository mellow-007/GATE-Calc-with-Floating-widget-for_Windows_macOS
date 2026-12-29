// Interactive demo: the GATE Calculator window on a simulated Windows 10 desktop.
// The window logic mirrors src/ui/controller.cpp and render.cpp; the engine is in engine.js.
(function () {
    'use strict';
    const D = window.CALC_DATA;
    const Engine = window.CalcEngine;
    const STAGE_W = 1280, STAGE_H = 720, WORK_H = STAGE_H - 40;  // 40 = taskbar
    const HELP_FONT = 0.92, HELP_GAP = 1.12, SWITCH_SPACE = 132, MIN_OPACITY = 30;
    const SETTINGS_KEY = 'GATECalculator_settings';

    let SCALE = 1;
    const stage = document.getElementById('stage');
    const stageWrap = document.getElementById('stage-wrap');
    const toastEl = document.getElementById('toast');

    // ---------- layout data ----------
    function keyName(id) {
        if (id.indexOf('keyPad_UserInput') === 0) return '';
        if (id.indexOf('keyPad_btn') === 0) return id.slice(10);
        return id.indexOf('keyPad_') === 0 ? id.slice(7) : '';
    }
    function makeLayout(kind) {
        const d = D[kind], DX = d.panelW - 463, DY = kind === '2027' ? -3 : 0;
        const rc = a => ({ x: a[0], y: a[1], w: a[2], h: a[3] });
        const boxes = d.boxes.map(b => ({ id: b.id, name: keyName(b.id), r: rc(b.r) }));
        return {
            kind, d, DX, DY,
            prefix: kind === '2027' ? 'new2027' : 'classic',
            panelW: d.panelW, panelH: d.panelH,
            DISPLAY_TEXT: kind === '2027' ? 11 : 20,
            WIDGET_W: 200, WIDGET_H: 51, HELP_H: 334 + DY,
            R_HELP: rc(d.help), R_MIN: rc(d.min), R_CLOSE: rc(d.close), R_MEMORY: rc(d.memory), R_HEADER: rc(d.header),
            RADIOS: d.radios.map(rc), boxes,
            dispExprBox: boxes.find(b => b.id === 'keyPad_UserInput1').r,
            dispEntryBox: boxes.find(b => b.id === 'keyPad_UserInput').r,
            R_HELPVIEW: { x: 11, y: 54 + DY, w: 435 + DX, h: 263 },
            R_SWITCH: { x: 21, y: 64 + DY, w: 415 + DX, h: 32 },
            R_OPACITY: { x: 21, y: 102 + DY, w: 415 + DX, h: 32 },
            R_SCROLL: { x: 448 + DX, y: 54 + DY, w: 8, h: 263 },
            R_SLIDERS: [{ x: 181, y: 134 + DY, w: 200, h: 28 }, { x: 181, y: 164 + DY, w: 200, h: 28 }],
            helpViewW: d.viewW, helpViewH: d.viewH, helpTextH: d.textH, helpLines: d.lines, helpBullets: d.bullets,
            radPos: d.rad,
        };
    }
    const LAYOUTS = { classic: makeLayout('classic'), '2027': makeLayout('2027') };

    const inside = (r, x, y) => x >= r.x && x < r.x + r.w && y >= r.y && y < r.y + r.h;
    const clamp = (v, a, b) => Math.min(b, Math.max(a, v));
    const NONE = { part: 'None', index: 0 };
    const sameTarget = (a, b) => a.part === b.part && a.index === b.index;
    const escHtml = s => s.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');

    // ---------- settings (same text format as %APPDATA%\GATECalculator\settings.ini) ----------
    function loadSettings() {
        const s = { hasPosition: false, x: 0, y: 0, onTop: true, opacityOn: false, calcOpacity: 100, widgetOpacity: 100 };
        let text = '';
        try { text = localStorage.getItem(SETTINGS_KEY) || ''; } catch (e) { text = ''; }
        let hasX = false, hasY = false;
        for (const line of text.split(/\r?\n/)) {
            const eq = line.indexOf('=');
            if (eq === -1) continue;
            const key = line.slice(0, eq), value = parseInt(line.slice(eq + 1), 10);
            if (!/^-?\d+/.test(line.slice(eq + 1)) || !Number.isFinite(value) || value < -100000 || value > 100000) continue;
            if (key === 'x') { s.x = value; hasX = true; }
            else if (key === 'y') { s.y = value; hasY = true; }
            else if (key === 'ontop') s.onTop = value !== 0;
            else if (key === 'opacity') s.opacityOn = value !== 0;
            else if (key === 'calcopacity' && value >= 30 && value <= 100) s.calcOpacity = value;
            else if (key === 'widgetopacity' && value >= 30 && value <= 100) s.widgetOpacity = value;
        }
        s.hasPosition = hasX && hasY;
        return s;
    }
    function formatSettings(s) {
        let out = '';
        if (s.hasPosition) out += 'x=' + s.x + '\ny=' + s.y + '\n';
        out += 'ontop=' + (s.onTop ? 1 : 0) + '\nopacity=' + (s.opacityOn ? 1 : 0) +
            '\ncalcopacity=' + s.calcOpacity + '\nwidgetopacity=' + s.widgetOpacity + '\n';
        return out;
    }
    function saveAppSettings(app) {
        const s = { hasPosition: true, x: Math.round(app.x), y: Math.round(app.y), onTop: app.onTop, opacityOn: app.opacityOn, calcOpacity: app.opacity[0], widgetOpacity: app.opacity[1] };
        try { localStorage.setItem(SETTINGS_KEY, formatSettings(s)); } catch (e) {}
    }
    function saveGlobalSettings() {
        // When the page is left, keep the last position and switches of each open calculator.
        const list = calcList().sort((a, b) => topOf(a) - topOf(b));
        for (const c of list) saveAppSettings(c);
    }

    // ---------- z-order and taskbar ----------
    let zCounter = 0;
    // Both calculator designs can be open at the same time.
    const calcs = { classic: null, '2027': null };
    let notes = null;
    const calcList = () => [calcs.classic, calcs['2027']].filter(Boolean);
    const appsEl = document.getElementById('tb-apps');
    function bringToFront(win) {
        if (win === notes && win.min) { win.min = false; win.el.style.display = ''; }
        win.el.style.zIndex = (win.onTop ? 5000 : 100) + (++zCounter);
        renderTaskbar();
    }
    function applyOnTop(app) {
        app.el.style.zIndex = (app.onTop ? 5000 : 100) + (++zCounter);
        renderTaskbar();
    }
    function topOf(win) { return parseInt(win.el.style.zIndex, 10) || 0; }
    let tbSig = '';
    function renderTaskbar() {
        // Build the taskbar list only when the apps or the active app change.
        const visible = [calcs.classic, calcs['2027'], notes].filter(w => w && !w.min);
        let front = null;
        for (const w of visible) if (!front || topOf(w) > topOf(front)) front = w;
        const items = [];
        for (const k of ['classic', '2027']) {
            const c = calcs[k];
            if (c) items.push({ key: 'c' + k, win: c, label: k === '2027' ? 'GATE Calculator (Latest design)' : 'GATE Calculator (Old design)', icon: '<img src="demo/icon.png" alt="">', active: c === front });
        }
        if (notes) items.push({ key: 'pdf', win: notes, label: 'Aptitude_Practice.pdf', icon: '<svg viewBox="0 0 48 48"><path d="M10 4h20l10 10v30H10z" fill="#fff"/><rect x="6" y="22" width="28" height="12" rx="2" fill="#d93025"/></svg>', active: notes === front });
        const sig = items.map(it => it.key + (it.active ? '1' : '0')).join('|');
        if (sig === tbSig) return;
        tbSig = sig;
        appsEl.innerHTML = '';
        for (const it of items) {
            const d = document.createElement('div');
            d.className = 'tb-app running' + (it.active ? ' active' : '');
            d.innerHTML = it.icon + '<span>' + escHtml(it.label) + '</span>';
            d.addEventListener('pointerdown', e => { e.preventDefault(); bringToFront(it.win); });
            appsEl.appendChild(d);
        }
    }

    // ---------- Calculator window ----------
    class CalcApp {
        constructor(kind) {
            this.kind = kind;
            this.L = LAYOUTS[kind];
            const saved = loadSettings();
            this.engine = new Engine();
            this.degrees = true;
            this.help = false;
            this.mini = false;
            this.onTop = saved.onTop;
            this.opacityOn = saved.opacityOn;
            this.opacity = [saved.calcOpacity, saved.widgetOpacity];
            this.hover = NONE;
            this.pressed = NONE;
            this.scroll = 0;
            this.grab = 0;
            this.dragging = null;
            this.fadeStart = -1e9;
            this.fadeFrom = 0;
            this.memTarget = false;
            this.tickId = 0;

            const w = this.width(), h = this.height();
            this.x = saved.hasPosition ? saved.x : Math.round((STAGE_W - w) / 2);
            this.y = saved.hasPosition ? saved.y : Math.round((WORK_H - h) / 2);
            // Keep the title bar on the desktop if the saved position is off-screen.
            const head = { x: this.x, y: this.y, w: 200, h: 39 };
            if (!(head.x + head.w > 0 && head.x < STAGE_W && head.y + head.h > 0 && head.y < WORK_H)) {
                this.x = Math.round((STAGE_W - w) / 2);
                this.y = Math.round((WORK_H - h) / 2);
            }
            this.x = clamp(this.x, 120 - w, STAGE_W - 120);
            this.y = clamp(this.y, 0, WORK_H - 39);

            const el = document.createElement('div');
            el.className = 'calc-window';
            el.innerHTML =
                '<div class="c-skin"></div><div class="c-hot"></div><div class="c-rad"></div>' +
                '<div class="c-disp c-disp1"></div><div class="c-disp c-disp0"></div><div class="c-mem">M</div>' +
                '<div class="c-help"></div><div class="c-scroll"><div class="c-thumb"></div></div>';
            this.el = el;
            this.skinEl = el.querySelector('.c-skin');
            this.hotEl = el.querySelector('.c-hot');
            this.radEl = el.querySelector('.c-rad');
            this.dispExprEl = el.querySelector('.c-disp1');
            this.dispEntryEl = el.querySelector('.c-disp0');
            this.memEl = el.querySelector('.c-mem');
            this.helpEl = el.querySelector('.c-help');
            this.scrollEl = el.querySelector('.c-scroll');
            this.thumbEl = el.querySelector('.c-thumb');
            stage.appendChild(el);

            this._down = e => this.onDown(e);
            this._move = e => this.onMove(e);
            this._up = e => this.onUp(e);
            this._leave = () => { if (this.pressed.part === 'None' && !this.dragging && this.hover.part !== 'None') { this.hover = NONE; this.renderHot(); } };
            this._wheel = e => this.onWheel(e);
            el.addEventListener('pointerdown', this._down);
            el.addEventListener('pointermove', this._move);
            el.addEventListener('pointerup', this._up);
            el.addEventListener('pointercancel', this._up);
            el.addEventListener('pointerleave', this._leave);
            el.addEventListener('wheel', this._wheel, { passive: false });
            el.addEventListener('contextmenu', e => e.preventDefault());

            bringToFront(this);
            this.render();
        }
        width() { return this.mini ? this.L.WIDGET_W : this.L.panelW; }
        height() { return this.mini ? this.L.WIDGET_H : this.help ? this.L.HELP_H : this.L.panelH; }
        activeOpacity() { return this.opacityOn ? this.opacity[this.mini ? 1 : 0] : 100; }
        minRect() {
            if (this.mini) return { x: 141, y: 13, w: 16, h: 16 };
            return { x: this.L.R_MIN.x, y: this.L.R_CLOSE.y, w: this.L.R_CLOSE.w, h: this.L.R_CLOSE.h };
        }
        closeRect() {
            return this.mini ? { x: 171, y: 13, w: this.L.R_CLOSE.w, h: this.L.R_CLOSE.h } : this.L.R_CLOSE;
        }
        maxScroll() { return Math.max(0, this.L.helpTextH * HELP_GAP + SWITCH_SPACE - 263); }
        thumbRect() {
            const total = this.L.helpTextH * HELP_GAP + SWITCH_SPACE;
            const h = Math.max(30, 263 * 263 / total);
            const ms = this.maxScroll();
            return { x: this.L.R_SCROLL.x, y: this.L.R_SCROLL.y + (263 - h) * (ms > 0 ? this.scroll / ms : 0), w: 8, h };
        }
        scrollTo(v) { this.scroll = Math.min(this.maxScroll(), Math.max(0, v)); }

        hit(x, y) {
            const L = this.L;
            if (x < 0 || y < 0 || x >= this.width() || y >= this.height()) return NONE;
            if (inside(this.closeRect(), x, y)) return { part: 'Close', index: 0 };
            if (inside(this.minRect(), x, y)) return { part: 'MinMax', index: 0 };
            if (!this.mini && inside(L.R_HELP, x, y)) return { part: 'Help', index: 0 };
            if (y < L.R_HEADER.y + L.R_HEADER.h) return { part: 'Header', index: 0 };
            if (this.mini) return NONE;
            if (this.help) {
                const sw = { x: L.R_SWITCH.x, y: L.R_SWITCH.y - this.scroll, w: L.R_SWITCH.w, h: L.R_SWITCH.h };
                if (inside(L.R_HELPVIEW, x, y) && inside(sw, x, y)) return { part: 'Switch', index: 0 };
                if (inside(L.R_HELPVIEW, x, y)) {
                    const cy = y + this.scroll;
                    if (inside(L.R_OPACITY, x, cy)) return { part: 'OpacitySwitch', index: 0 };
                    for (let i = 0; i < 2; i++)
                        if (this.opacityOn && inside(L.R_SLIDERS[i], x, cy)) return { part: 'Slider', index: i };
                }
                if (inside(this.thumbRect(), x, y)) return { part: 'ScrollThumb', index: 0 };
                if (inside(L.R_SCROLL, x, y)) return { part: 'ScrollTrack', index: 0 };
                return NONE;
            }
            for (let i = 0; i < 2; i++) if (inside(L.RADIOS[i], x, y)) return { part: 'Radio', index: i };
            for (let i = 0; i < L.boxes.length; i++)
                if (L.boxes[i].name && inside(L.boxes[i].r, x, y)) return { part: 'Key', index: i };
            return NONE;
        }

        down(x, y) {
            this.hover = this.pressed = this.hit(x, y);
            if (this.pressed.part === 'Slider') this.slide(this.pressed.index, x);
            if (this.pressed.part === 'ScrollThumb') this.grab = y - this.thumbRect().y;
            if (this.pressed.part === 'ScrollTrack')
                this.scrollTo(this.scroll + (y < this.thumbRect().y ? -263 : 263) * 0.875);
        }
        move(x, y) {
            const L = this.L;
            if (this.pressed.part === 'ScrollThumb') {
                const range = L.R_SCROLL.h - this.thumbRect().h;
                if (range > 0) this.scrollTo((y - this.grab - L.R_SCROLL.y) / range * this.maxScroll());
            }
            if (this.pressed.part === 'Slider') this.slide(this.pressed.index, x);
            this.hover = this.hit(x, y);
        }
        slide(index, x) {
            const r = this.L.R_SLIDERS[index];
            const p = clamp((x - r.x) / r.w, 0, 1);
            this.opacity[index] = MIN_OPACITY + Math.round(p * (100 - MIN_OPACITY));
        }
        up(x, y) {
            const was = this.pressed, now = this.hit(x, y);
            this.pressed = NONE;
            this.hover = now;
            if (was.part === 'Slider') return 'Opacity';
            if (!sameTarget(was, now)) return 'None';
            let result = 'None';
            switch (now.part) {
                case 'Key': this.engine.press(this.L.boxes[now.index].name); break;
                case 'Radio': this.degrees = now.index === 0; this.engine.setDegrees(this.degrees); break;
                case 'Help': this.help = !this.help; result = 'Resize'; break;
                case 'MinMax': this.mini = !this.mini; result = 'Resize'; break;
                case 'Close': return 'Close';
                case 'OpacitySwitch': this.opacityOn = !this.opacityOn; result = 'Opacity'; break;
                case 'Switch': this.onTop = !this.onTop; result = 'OnTop'; break;
                default: break;
            }
            if (result === 'Resize') this.hover = this.hit(x, y);
            return result;
        }
        wheel(notches) { if (this.help && !this.mini) this.scrollTo(this.scroll - notches * 100); }

        memoryAlpha(now) {
            const at = t => {
                const p = clamp((t - this.fadeStart) / 1000, 0, 1);
                const to = this.memTarget ? 1 : 0;
                return this.fadeFrom + (to - this.fadeFrom) * (p * p * (3 - 2 * p));
            };
            if (this.engine.memoryShown() !== this.memTarget) {
                this.fadeFrom = at(now);
                this.fadeStart = now;
                this.memTarget = this.engine.memoryShown();
            }
            return at(now);
        }
        fading(now) { return now < this.fadeStart + 1000; }
        updateMemory(now) {
            const alpha = this.memoryAlpha(now);
            const showMem = !this.mini && !this.help && alpha > 0;
            this.memEl.style.opacity = alpha;
            this.memEl.style.visibility = showMem ? 'visible' : 'hidden';
            return alpha;
        }
        scheduleTick() {
            if (this.tickId) return;
            this.tickId = requestAnimationFrame(() => {
                this.tickId = 0;
                if (!this.el.isConnected) return;
                const now = performance.now();
                this.updateMemory(now);
                if (this.fading(now)) this.scheduleTick();
            });
        }

        local(e) {
            // Cache the window rect, so a hover move does not force a layout read.
            let r = this._rect;
            if (!r) r = this._rect = this.el.getBoundingClientRect();
            return { x: (e.clientX - r.left) / SCALE, y: (e.clientY - r.top) / SCALE };
        }
        onDown(e) {
            if (e.button !== undefined && e.button !== 0) return;
            e.preventDefault();
            this._rect = null;
            bringToFront(this);
            try { this.el.setPointerCapture(e.pointerId); } catch (err) {}
            const p = this.local(e);
            const t = this.hit(p.x, p.y);
            this.hover = this.pressed = t;
            if (t.part === 'Header') {
                const sp = stagePoint(e);
                this.dragging = { sx0: sp.x, sy0: sp.y, ox: this.x, oy: this.y };
                this.el.classList.add('dragging');
                this.render();
                return;
            }
            this.down(p.x, p.y);
            this.render();
        }
        onMove(e) {
            if (this.dragging) {
                // Move with a transform (no layout or repaint per frame). Commit left/top on drop.
                const sp = stagePoint(e), w = this.width();
                this.x = Math.round(clamp(this.dragging.ox + (sp.x - this.dragging.sx0), 120 - w, STAGE_W - 120));
                this.y = Math.round(clamp(this.dragging.oy + (sp.y - this.dragging.sy0), 0, WORK_H - 39));
                this.el.style.transform = 'translate(' + (this.x - this.dragging.ox) + 'px,' + (this.y - this.dragging.oy) + 'px)';
                this._rect = null;
                return;
            }
            const p = this.local(e);
            if (this.pressed.part === 'None') {
                const t = this.hit(p.x, p.y);
                // Hover change: update only the hover highlight and the cursor.
                if (!sameTarget(t, this.hover)) { this.hover = t; this.renderHot(); }
                return;
            }
            if (this.pressed.part === 'Slider' || this.pressed.part === 'ScrollThumb') {
                this.move(p.x, p.y);
                this.render();
            }
        }
        onUp(e) {
            let p;
            try { p = this.local(e); } catch (err) { p = { x: -1, y: -1 }; }
            if (this.dragging) {
                this.dragging = null;
                this.el.classList.remove('dragging');
                this.el.style.transform = '';
                this._rect = null;
                this.pressed = NONE;
                this.hover = this.hit(p.x, p.y);
                saveAppSettings(this);
                this.render();
                return;
            }
            if (this.pressed.part === 'None' && !e.target) return;
            const a = this.up(p.x, p.y);
            if (a === 'Close') { this.destroy(); return; }
            if (a === 'Resize') this.applyGeometry();
            if (a === 'OnTop') { applyOnTop(this); saveAppSettings(this); }
            if (a === 'Opacity') saveAppSettings(this);
            this.render();
        }
        onWheel(e) {
            e.preventDefault();
            if (!this.help || this.mini) return;
            this.wheel(-e.deltaY / 100);
            this.render();
        }
        applyGeometry() {
            this.el.style.left = this.x + 'px';
            this.el.style.top = this.y + 'px';
            this.el.style.width = this.width() + 'px';
            this.el.style.height = this.height() + 'px';
            this._rect = null;
        }
        destroy() {
            saveAppSettings(this);
            if (this.tickId) cancelAnimationFrame(this.tickId);
            this.el.remove();
            if (calcs[this.kind] === this) calcs[this.kind] = null;
            renderTaskbar();
        }

        // Hover / pressed highlight and cursor. Cheap to call on every hover change.
        renderHot() {
            const L = this.L;
            let hot = null;
            if (!this.mini) {
                if (this.help) {
                    if (this.hover.part === 'Help') hot = { img: 'helphover', r: L.R_HELP, full: false };
                } else if (this.pressed.part === 'Key') {
                    hot = { img: 'press', r: L.boxes[this.pressed.index].r, full: true };
                } else if (this.hover.part === 'Key') {
                    hot = { img: 'hover', r: L.boxes[this.hover.index].r, full: true };
                }
            }
            const s = this.hotEl.style;
            if (hot) {
                const key = L.prefix + hot.img + hot.r.x + ',' + hot.r.y;
                if (this._hotKey !== key) {
                    this._hotKey = key;
                    s.display = 'block';
                    s.left = hot.r.x + 'px'; s.top = hot.r.y + 'px'; s.width = hot.r.w + 'px'; s.height = hot.r.h + 'px';
                    s.backgroundImage = 'url(demo/skins/' + L.prefix + '_' + hot.img + '.png)';
                    s.backgroundSize = hot.full ? L.panelW + 'px ' + L.panelH + 'px' : '463px 39px';  // image natural CSS size
                    s.backgroundPosition = '-' + hot.r.x + 'px -' + hot.r.y + 'px';
                }
            } else if (this._hotKey !== '') {
                this._hotKey = '';
                s.display = 'none';
            }
            const hand = ['Key', 'Help', 'MinMax', 'Close', 'Switch', 'OpacitySwitch', 'Slider'].indexOf(this.hover.part) !== -1;
            const cur = this.dragging ? 'default' : hand ? 'pointer' : 'default';
            if (this._cur !== cur) { this._cur = cur; this.el.style.cursor = cur; }
        }

        render() {
            const L = this.L, el = this.el;
            const skin = this.mini ? 'mini' : this.help ? 'help' : 'main';
            const w = this.width(), h = this.height();
            const geo = this.x + ',' + this.y + ',' + w + ',' + h;
            if (this._geo !== geo) {
                this._geo = geo;
                this._rect = null;
                const s = el.style;
                s.left = this.x + 'px'; s.top = this.y + 'px'; s.width = w + 'px'; s.height = h + 'px';
            }
            const op = String(this.activeOpacity() / 100);
            if (this._op !== op) { this._op = op; el.style.opacity = op; }
            if (this._skinUrl !== skin) {
                this._skinUrl = skin;
                this.skinEl.style.backgroundImage = 'url(demo/skins/' + L.prefix + '_' + skin + '.png)';
            }
            this.renderHot();

            // Deg / Rad overlay.
            if (!this.mini && !this.help && !this.degrees) {
                const rp = L.radPos, s = this.radEl.style;
                s.display = 'block';
                s.left = rp[0] + 'px'; s.top = rp[1] + 'px'; s.width = rp[2] + 'px'; s.height = rp[3] + 'px';
                s.backgroundImage = 'url(demo/skins/' + L.prefix + '_rad.png)';
                s.backgroundSize = rp[2] + 'px ' + rp[3] + 'px';
            } else this.radEl.style.display = 'none';

            // Displays and memory indicator.
            const showDisplays = !this.mini && !this.help;
            const dt = L.DISPLAY_TEXT;
            const setDisp = (node, box, text) => {
                const s = node.style;
                if (!showDisplays) { if (node._shown) { node._shown = false; s.display = 'none'; } return; }
                if (node._shown !== true) {
                    node._shown = true;
                    s.display = 'block';
                    s.left = box.x + 'px';
                    s.top = (box.y + (30 - dt * 1.4) / 2) + 'px';
                    s.width = (box.w - 6) + 'px';
                    s.height = box.h + 'px';
                    s.fontSize = dt + 'px';
                    s.lineHeight = (dt * 1.4) + 'px';
                    s.textAlign = 'right';
                    node._shownBox = box;
                }
                if (node._text !== text) { node._text = text; node.textContent = text; }
            };
            setDisp(this.dispExprEl, L.dispExprBox, this.engine.expression());
            setDisp(this.dispEntryEl, L.dispEntryBox, this.engine.entry());
            if (!this.memEl._placed) {
                this.memEl._placed = true;
                const ms = this.memEl.style;
                ms.left = L.R_MEMORY.x + 'px'; ms.top = L.R_MEMORY.y + 'px'; ms.width = '30px'; ms.height = '20px';
            }
            const now = performance.now();
            this.updateMemory(now);
            if (this.fading(now)) this.scheduleTick();

            this.renderHelp();
        }

        renderHelp() {
            const hEl = this.helpEl, sEl = this.scrollEl;
            if (!(this.help && !this.mini)) {
                if (this._helpShown) { hEl.style.display = 'none'; sEl.style.display = 'none'; hEl.innerHTML = ''; this._helpShown = false; this._buildKey = ''; }
                return;
            }
            const L = this.L, V = L.R_HELPVIEW, HF = HELP_FONT, G = HELP_GAP, DX = L.DX, sc = this.scroll;
            this._helpShown = true;
            hEl.style.display = 'block';
            hEl.style.left = V.x + 'px'; hEl.style.top = V.y + 'px';
            hEl.style.width = V.w + 'px'; hEl.style.height = V.h + 'px';

            // Rebuild the help DOM only when the scroll position or a switch changes.
            // Slider drags update three nodes per slider, so dragging stays smooth.
            const buildKey = L.prefix + '|' + sc + '|' + (this.onTop ? 1 : 0) + '|' + (this.opacityOn ? 1 : 0);
            if (buildKey !== this._buildKey) {
                this._buildKey = buildKey;

            const toggle = (on, left, top) =>
                '<span class="h-tg' + (on ? ' on' : '') + '" style="left:' + left + 'px;top:' + top + 'px"><i style="left:' + (on ? 20 : 2) + 'px"></i></span>';
            let h = '';
            // Always on top row.
            h += '<div class="h-row" style="left:10px;top:' + (10 - sc) + 'px;width:' + L.R_SWITCH.w + 'px;height:32px">' +
                '<span class="h-lab" style="left:11px;top:8px">Always on top</span>' + toggle(this.onTop, 368 + DX, 7) + '</div>';
            // Adjust opacity box: on/off switch plus two sliders.
            const ink = this.opacityOn ? '#000' : '#999';
            h += '<div class="h-box" style="left:10px;top:' + (48 - sc) + 'px;width:' + L.R_OPACITY.w + 'px;height:94px">' +
                '<span class="h-lab" style="left:11px;top:8px">Adjust opacity</span>' + toggle(this.opacityOn, 368 + DX, 7) + '</div>';
            const names = ['Calculator', 'Widget'];
            for (let i = 0; i < 2; i++) {
                const r = L.R_SLIDERS[i];
                const midAbs = r.y + r.h / 2 - sc;         // mid line, relative to window
                const midRel = midAbs - V.y;               // relative to help view
                const done = r.w * (this.opacity[i] - MIN_OPACITY) / (100 - MIN_OPACITY);
                const col = this.opacityOn ? '#4286f3' : '#aaa';
                h += '<span class="h-sname" style="left:21px;top:' + (midRel - 8) + 'px;color:' + ink + '">' + names[i] + '</span>';
                h += '<span class="h-sval sv' + i + '" style="left:' + (r.x + r.w + 10 - V.x) + 'px;top:' + (midRel - 8) + 'px;color:' + ink + '">' + this.opacity[i] + '%</span>';
                h += '<span class="h-track" style="left:' + (r.x - V.x) + 'px;top:' + (midRel - 2) + 'px;width:' + r.w + 'px"></span>';
                h += '<span class="h-fill sf' + i + '" style="left:' + (r.x - V.x) + 'px;top:' + (midRel - 2) + 'px"></span>';
                h += '<span class="h-knob sk' + i + '" style="top:' + (midRel - 7) + 'px"></span>';
            }
            // Help text lines.
            const ty = SWITCH_SPACE - sc;
            for (const l of L.helpLines) {
                const top = ty + l.y * G - 0.5;
                if (top > V.h + 16 || top + l.h < -16) continue;
                const left = 10 + (l.x - 10) * HF;
                const color = '#' + l.color.toString(16).padStart(6, '0');
                h += '<div class="hl' + (l.bold ? ' b' : '') + '" style="left:' + left + 'px;top:' + top + 'px;font-size:' + (l.size * HF).toFixed(2) + 'px;color:' + color + '">' + escHtml(l.text) + '</div>';
                if (l.underline)
                    h += '<div class="hu" style="left:' + left + 'px;top:' + (top + l.h - 2) + 'px;width:' + (l.w * HF).toFixed(2) + 'px;background:' + color + '"></div>';
            }
            for (const b of L.helpBullets) {
                const top = ty + (b[1] - 7) * G + 7;
                if (top < -10 || top > V.h + 10) continue;
                h += '<span class="h-bul" style="left:' + (10 + (b[0] - 10) * HF) + 'px;top:' + top + 'px"></span>';
            }
            const credits = ['Original calculator design: TCS iON.', 'App icon: Calculator icons created by Icon Place - Flaticon.'];
            credits.forEach((t, i) => {
                const top = ty + 722 * G + 16 * i;
                if (top < -10 || top > V.h + 10) return;
                h += '<div class="h-credit" style="left:10px;top:' + top + 'px">' + escHtml(t) + '</div>';
            });
            hEl.innerHTML = h;
                this._sl = [0, 1].map(i => ({
                    fill: hEl.querySelector('.sf' + i), knob: hEl.querySelector('.sk' + i), val: hEl.querySelector('.sv' + i)
                }));
            }
            const colNow = this.opacityOn ? '#4286f3' : '#aaa';
            for (let i = 0; i < 2; i++) {
                const r = L.R_SLIDERS[i], n = this._sl[i];
                const done = r.w * (this.opacity[i] - MIN_OPACITY) / (100 - MIN_OPACITY);
                n.val.textContent = this.opacity[i] + '%';
                n.fill.style.width = done + 'px';
                n.fill.style.background = colNow;
                n.knob.style.left = (r.x - V.x + done - 7) + 'px';
                n.knob.style.background = colNow;
            }

            // Scroll bar.
            sEl.style.display = 'block';
            sEl.style.left = L.R_SCROLL.x + 'px'; sEl.style.top = L.R_SCROLL.y + 'px';
            sEl.style.width = '8px'; sEl.style.height = '263px';
            const t = this.thumbRect();
            const active = this.pressed.part === 'ScrollThumb' || this.hover.part === 'ScrollThumb';
            this.thumbEl.style.top = (t.y - L.R_SCROLL.y) + 'px';
            this.thumbEl.style.height = t.h + 'px';
            this.thumbEl.style.background = active ? '#777' : '#999';
        }
    }

    // ---------- Fake PDF window (to test Always on top and opacity) ----------
    function openNotes() {
        if (notes) { bringToFront(notes); return; }
        const el = document.createElement('div');
        el.className = 'pdf-window';
        el.innerHTML =
            '<div class="pdf-titlebar"><span class="pdf-badge">PDF</span><span class="pdf-title">Aptitude_Practice.pdf - PDF reader</span><span class="pdf-min" title="Minimize">&#8212;</span><span class="pdf-max" title="Maximize">&#9633;</span><span class="pdf-rest" title="Restore down">&#10064;</span><span class="pdf-x" title="Close">&#10005;</span></div>' +
            '<div class="pdf-toolbar"><span>File</span><span>Edit</span><span>View</span><span class="pdf-hint">Drag the calculator over this page</span></div>' +
            '<div class="pdf-body"><div class="pdf-page">' +
            '<h1>Aptitude Practice &mdash; General Aptitude</h1><div class="meta">Practice Set 01 &middot; Quantitative Aptitude &middot; Mock test conditions</div>' +
            '<ol>' +
            '<li>A shopkeeper marks an article 40% above cost and gives a discount of 25%. What is the profit percent?</li>' +
            '<li>The mean of 5 numbers is 32. If one number is removed, the mean becomes 30. What number was removed?</li>' +
            '<li>A train 180 m long crosses a pole in 9 s. How long does it take to cross a 240 m platform?</li>' +
            '<li>A sum doubles in 8 years at simple interest. In how many years will it become four times?</li>' +
            '<li>Two pipes fill a tank in 12 and 18 minutes. Both are open for 4 minutes, then the first is closed. How long in total?</li>' +
            '</ol>' +
            '</div></div>';
        stage.appendChild(el);
        const state = { el, x: 700, y: 68, w: 500, h: 470, max: false, prev: null, dragging: null, lastDown: 0, min: false };
        const apply = () => {
            el.style.transform = '';
            el.style.left = state.x + 'px';
            el.style.top = state.y + 'px';
            el.style.width = state.w + 'px';
            el.style.height = state.h + 'px';
        };
        const toggleMax = () => {
            if (!state.max) {
                state.prev = { x: state.x, y: state.y, w: state.w, h: state.h };
                state.x = 0; state.y = 0; state.w = STAGE_W; state.h = WORK_H;
                state.max = true;
            } else {
                state.x = state.prev.x; state.y = state.prev.y; state.w = state.prev.w; state.h = state.prev.h;
                state.max = false;
            }
            state.dragging = null;
            el.classList.toggle('maximized', state.max);
            apply();
        };
        state.toggleMax = toggleMax;
        apply();
        notes = state;
        bringToFront(state);
        el.addEventListener('pointerdown', e => {
            if (e.button !== undefined && e.button !== 0) return;
            bringToFront(state);
            if (e.target.closest('.pdf-x')) { closeNotes(); return; }
            if (e.target.closest('.pdf-min')) {
                // Minimize: hide the window. Its taskbar button brings it back.
                state.dragging = null;
                state.min = true;
                el.style.display = 'none';
                renderTaskbar();
                return;
            }
            if (e.target.closest('.pdf-max, .pdf-rest')) { toggleMax(); return; }
            if (e.target.closest('.pdf-titlebar')) {
                // Double-click the title bar to maximise or restore.
                const now = performance.now();
                if (now - state.lastDown < 400) { state.lastDown = 0; toggleMax(); return; }
                if (state.max) { state.lastDown = now; return; }
                const p = stagePoint(e);
                state.dragging = { dx: p.x - state.x, dy: p.y - state.y, ox: state.x, oy: state.y, moved: false };
                el.classList.add('shifting');
                try { el.setPointerCapture(e.pointerId); } catch (err) {}
                e.preventDefault();
            }
        });
        el.addEventListener('pointermove', e => {
            if (!state.dragging) return;
            state.dragging.moved = true;
            const p = stagePoint(e);
            state.x = Math.round(clamp(p.x - state.dragging.dx, 120 - state.w, STAGE_W - 120));
            state.y = Math.round(clamp(p.y - state.dragging.dy, 0, WORK_H - 34));
            el.style.transform = 'translate(' + (state.x - state.dragging.ox) + 'px,' + (state.y - state.dragging.oy) + 'px)';
        });
        const end = () => {
            // A plain title-bar click (no drag) counts as the first click of a double-click.
            if (state.dragging && !state.dragging.moved) state.lastDown = performance.now();
            if (state.dragging) { state.dragging = null; el.classList.remove('shifting'); apply(); }
        };
        el.addEventListener('pointerup', end);
        el.addEventListener('pointercancel', end);
    }
    function closeNotes() {
        if (!notes) return;
        notes.el.remove();
        notes = null;
        renderTaskbar();
    }
    function stagePoint(e) {
        const r = stage.getBoundingClientRect();
        return { x: (e.clientX - r.left) / SCALE, y: (e.clientY - r.top) / SCALE };
    }

    // ---------- launching and desktop icons ----------
    function launch(kind) {
        if (kind === 'pdf') { openNotes(); return; }
        if (calcs[kind]) { bringToFront(calcs[kind]); return; }
        const app = new CalcApp(kind);
        calcs[kind] = app;
        // If the other design is open, move the new window a little so both are easy to see.
        const other = kind === 'classic' ? calcs['2027'] : calcs.classic;
        if (other) {
            app.x = clamp(app.x + 60, 120 - app.width(), STAGE_W - 120);
            app.y = clamp(app.y + 48, 0, WORK_H - 39);
            app.render();
        }
        renderTaskbar();
        showToast((kind === '2027' ? 'GATE Calculator (Latest design)' : 'GATE Calculator (Old design)') + ' opened. The keyboard is disabled: use the mouse.');
    }
    document.querySelectorAll('[data-open]').forEach(node => {
        if (node.classList.contains('dicon')) {
            node.addEventListener('click', () => {
                document.querySelectorAll('.dicon.sel').forEach(n => n.classList.remove('sel'));
                node.classList.add('sel');
                if (window.matchMedia && window.matchMedia('(hover: none)').matches) launch(node.dataset.open);
            });
            node.addEventListener('dblclick', () => launch(node.dataset.open));
        } else {
            node.addEventListener('click', () => launch(node.dataset.open));
        }
    });
    document.addEventListener('pointerdown', e => {
        if (!e.target.closest('.dicon')) document.querySelectorAll('.dicon.sel').forEach(n => n.classList.remove('sel'));
    });

    // ---------- reset, clock, toast, scale ----------
    function resetDemo() {
        try { localStorage.removeItem(SETTINGS_KEY); } catch (e) {}
        closeNotes();
        for (const k in calcs) if (calcs[k]) { calcs[k].el.remove(); calcs[k] = null; }
        location.reload();
    }
    document.getElementById('reset-demo').addEventListener('click', resetDemo);

    function updateClock() {
        const now = new Date();
        let h = now.getHours(), m = now.getMinutes();
        const ap = h >= 12 ? 'PM' : 'AM';
        h = h % 12; if (h === 0) h = 12;
        document.getElementById('clock-time').textContent = h + ':' + String(m).padStart(2, '0') + ' ' + ap;
        document.getElementById('clock-date').textContent = (now.getMonth() + 1) + '/' + now.getDate() + '/' + now.getFullYear();
    }
    updateClock();
    setInterval(updateClock, 10000);

    let toastTimer = 0;
    function showToast(text) {
        toastEl.textContent = text;
        toastEl.classList.add('show');
        clearTimeout(toastTimer);
        toastTimer = setTimeout(() => toastEl.classList.remove('show'), 2400);
    }

    // Keyboard is disabled, as in the original app. Tell the user instead of typing.
    document.addEventListener('keydown', e => {
        if (e.ctrlKey || e.metaKey || e.altKey) return;
        if (calcList().some(c => !c.mini)) showToast('Keyboard is disabled — use the mouse, as in the real app.');
    });

    // Size the parent page gives to the demo (sent by postMessage). Works also on file:// pages.
    let embedAvailW = Infinity, embedAvailH = Infinity;
    function fit() {
        // Also fit the height: the whole desktop must show in one screen, with no page scroll.
        let availW, availH;
        if (window.self !== window.top) {
            availW = Number.isFinite(embedAvailW) ? embedAvailW : (stageWrap.clientWidth || STAGE_W);
            availH = embedAvailH;
            if (!Number.isFinite(availH)) {
                try { availH = window.top.innerHeight - 120; } catch (e) { availH = Infinity; }
            }
        } else {
            availW = stageWrap.clientWidth || STAGE_W;
            availH = window.innerHeight - 76;
        }
        if (!(availH > 220)) availH = Infinity;
        SCALE = Math.min(1, availW / STAGE_W, availH / STAGE_H);
        const w = Math.round(STAGE_W * SCALE), h = Math.round(STAGE_H * SCALE);
        stage.style.transform = 'scale(' + SCALE + ')';
        // In the embedded page the parent makes the frame exactly w wide, so no side margin.
        stage.style.marginLeft = (window.self === window.top) ? Math.max(0, Math.round((availW - w) / 2)) + 'px' : '0px';
        stageWrap.style.height = h + 'px';
        for (const c of calcList()) c._rect = null;
        if (window.self !== window.top) {
            try { window.parent.postMessage({ type: 'gateDemoHeight', height: h, width: w }, '*'); } catch (e) {}
        }
    }
    window.addEventListener('resize', fit);
    // The parent page tells the demo how much height it has, and when its window changes size.
    window.addEventListener('message', e => {
        const d = e.data;
        if (!d || d.type !== 'gateDemoFit') return;
        if (Number.isFinite(d.availW)) embedAvailW = d.availW;
        if (Number.isFinite(d.availH)) embedAvailH = d.availH;
        fit();
    });
    fit();


    // Decode the skin images the user needs first, right away. The others wait for idle time,
    // so the first screen appears sooner.
    const preloadSkins = names => {
        for (const p of ['classic', 'new2027'])
            for (const n of names) { const im = new Image(); im.src = 'demo/skins/' + p + '_' + n + '.png'; }
    };
    preloadSkins(['main', 'hover', 'press']);
    const whenIdle = window.requestIdleCallback || (fn => setTimeout(fn, 400));
    whenIdle(() => preloadSkins(['rad', 'help', 'helphover', 'mini']));

    // Save position when the page is left (like WM_ENDSESSION on Windows).
    window.addEventListener('pagehide', saveGlobalSettings);

    // Open the classic calculator and the PDF at start, so the demo is ready to try.
    launch('classic');
    openNotes();
    showToast('Drag the calculator over the PDF. Press Help for Always on top and opacity.');

    // Small handle for automated checks.
    window.__gateDemo = { get calc() { return calcs.classic || calcs['2027']; }, get calcs() { return calcs; }, get notes() { return notes; }, get scale() { return SCALE; } };
})();
