// Window, mouse, DPI and saved settings. Behaviour is in controller.cpp, drawing in render.cpp.
//   GATE-Calculator.exe --shot out.png [main|help|mini|rad|hover|press] [scale]   renders one frame to a PNG
#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <cwchar>
#include <cstdlib>
#include <string>
#include "render.h"
#include "settings.h"

static Controller g_app;
static ID2D1Factory* g_d2d;
static IDWriteFactory* g_dw;
static IWICImagingFactory* g_wic;
static ID2D1HwndRenderTarget* g_rt;
static Skin g_skin;
static bool g_tracking;  // waiting for WM_MOUSELEAVE

static UINT dpiOf(HWND h) {
    auto f = (UINT(WINAPI*)(HWND))(void*)GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow");
    if (f) return f(h);
    HDC dc = GetDC(h);
    UINT d = GetDeviceCaps(dc, LOGPIXELSX);
    ReleaseDC(h, dc);
    return d;
}
static void discard() {
    g_skin.release();
    if (g_rt) { g_rt->Release(); g_rt = nullptr; }
}

// ---- settings: %APPDATA%\GATECalculator\settings.ini ----
static std::wstring settingsPath(bool createFolder) {
    wchar_t base[MAX_PATH];
    const DWORD n = GetEnvironmentVariableW(L"APPDATA", base, MAX_PATH);
    if (n == 0 || n >= MAX_PATH) return L"";
    const std::wstring folder = std::wstring(base) + L"\\GATECalculator";
    if (createFolder) CreateDirectoryW(folder.c_str(), nullptr);
    return folder + L"\\settings.ini";
}
static Settings loadSettings() {
    HANDLE f = CreateFileW(settingsPath(false).c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return Settings{};
    char buf[512];
    DWORD got = 0;
    if (!ReadFile(f, buf, sizeof buf, &got, nullptr)) got = 0;
    CloseHandle(f);
    return parseSettings(std::string(buf, got));
}
static void saveSettings(HWND h) {
    Settings s;
    s.onTop = g_app.onTop;
    s.opacityOn = g_app.opacityOn;
    s.calcOpacity = g_app.opacity[0];
    s.widgetOpacity = g_app.opacity[1];
    RECT r;
    if (!IsIconic(h) && GetWindowRect(h, &r)) { s.hasPosition = true; s.x = r.left; s.y = r.top; }
    else {  // minimised to the taskbar: keep the position already saved
        const Settings old = loadSettings();
        s.hasPosition = old.hasPosition; s.x = old.x; s.y = old.y;
    }
    HANDLE f = CreateFileW(settingsPath(true).c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    const std::string text = formatSettings(s);
    DWORD written = 0;
    WriteFile(f, text.data(), (DWORD)text.size(), &written, nullptr);
    CloseHandle(f);
}

// ---- window ----
static SIZE pixelSize(HWND h) {
    const float s = dpiOf(h) / 96.0f;
    return {(LONG)(g_app.width() * s + .5f), (LONG)(g_app.height() * s + .5f)};
}
static void applyShape(HWND h) {
    const float s = dpiOf(h) / 96.0f;
    RECT r;
    GetClientRect(h, &r);
    SetWindowRgn(h, CreateRoundRectRgn(0, 0, r.right + 1, r.bottom + 1, (int)(10 * s), (int)(10 * s)), TRUE);
}
// The window is only made "layered" while it is see-through.
static void applyOpacity(HWND h) {
    const int percent = g_app.activeOpacity();
    const LONG_PTR style = GetWindowLongPtrW(h, GWL_EXSTYLE);
    const LONG_PTR wanted = percent < 100 ? style | WS_EX_LAYERED : style & ~(LONG_PTR)WS_EX_LAYERED;
    if (wanted != style) SetWindowLongPtrW(h, GWL_EXSTYLE, wanted);
    if (percent < 100) SetLayeredWindowAttributes(h, 0, (BYTE)((percent * 255 + 50) / 100), LWA_ALPHA);
    if (wanted != style) InvalidateRect(h, nullptr, FALSE);
}

// Full, Help and widget sizes. The top-left corner stays put, as in the browser.
static void resize(HWND h) {
    const SIZE z = pixelSize(h);
    SetWindowPos(h, nullptr, 0, 0, z.cx, z.cy, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    applyShape(h);
    applyOpacity(h);
    InvalidateRect(h, nullptr, FALSE);
}
static void applyOnTop(HWND h) {
    SetWindowPos(h, g_app.onTop ? HWND_TOPMOST : HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

static void paint(HWND h) {
    PAINTSTRUCT ps;
    BeginPaint(h, &ps);
    if (!g_rt) {
        RECT r;
        GetClientRect(h, &r);
        auto props = D2D1::RenderTargetProperties();
        props.dpiX = props.dpiY = (float)dpiOf(h);
        if (SUCCEEDED(g_d2d->CreateHwndRenderTarget(props,
                D2D1::HwndRenderTargetProperties(h, D2D1::SizeU(r.right, r.bottom)), &g_rt)))
            g_skin.load(g_rt, g_wic);
    }
    if (g_rt && g_skin.ready()) {
        const double now = (double)GetTickCount64();
        const float alpha = g_app.memoryAlpha(now);
        g_rt->BeginDraw();
        g_rt->Clear(D2D1::ColorF(0xaaaaaa));
        DrawCalculator(g_rt, g_dw, g_skin, UiState{&g_app, alpha});
        if (g_rt->EndDraw() == D2DERR_RECREATE_TARGET) { discard(); InvalidateRect(h, nullptr, FALSE); }
        if (g_app.fading(now)) SetTimer(h, 1, 15, nullptr);
        else KillTimer(h, 1);
    }
    EndPaint(h, &ps);
}

// Mouse position from a client-area message, in CSS pixels.
static void point(HWND h, LPARAM l, float& x, float& y) {
    const float s = dpiOf(h) / 96.0f;
    x = GET_X_LPARAM(l) / s;
    y = GET_Y_LPARAM(l) / s;
}
static Target underCursor(HWND h) {
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(h, &pt);
    const float s = dpiOf(h) / 96.0f;
    return g_app.hit(pt.x / s, pt.y / s);
}

static LRESULT CALLBACK proc(HWND h, UINT msg, WPARAM w, LPARAM l) {
    float x, y;
    switch (msg) {
    case WM_PAINT: paint(h); return 0;
    case WM_TIMER: InvalidateRect(h, nullptr, FALSE); return 0;
    case WM_SIZE:
        if (g_rt && w != SIZE_MINIMIZED && FAILED(g_rt->Resize(D2D1::SizeU(LOWORD(l), HIWORD(l))))) discard();
        return 0;
    case WM_NCHITTEST: {
        POINT pt{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
        ScreenToClient(h, &pt);
        const float s = dpiOf(h) / 96.0f;
        return g_app.hit(pt.x / s, pt.y / s).part == Part::Header ? HTCAPTION : HTCLIENT;
    }
    case WM_SETCURSOR:
        if (LOWORD(l) == HTCLIENT) {
            const Part p = underCursor(h).part;
            const bool hand = p == Part::Key || p == Part::Help || p == Part::MinMax || p == Part::Close || p == Part::Switch ||
                              p == Part::OpacitySwitch || p == Part::Slider;
            SetCursor(LoadCursorW(nullptr, (LPCWSTR)(hand ? IDC_HAND : IDC_ARROW)));
            return TRUE;
        }
        break;
    case WM_MOUSEMOVE: {
        if (!g_tracking) {
            TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
            g_tracking = TrackMouseEvent(&t) != 0;
        }
        const Target before = g_app.hover;
        const float scrolled = g_app.scroll;
        point(h, l, x, y);
        g_app.move(x, y);
        applyOpacity(h);
        if (before != g_app.hover || scrolled != g_app.scroll || g_app.pressed.part == Part::Slider)
            InvalidateRect(h, nullptr, FALSE);
        return 0;
    }
    case WM_MOUSELEAVE:
        g_tracking = false;
        g_app.leave();
        InvalidateRect(h, nullptr, FALSE);
        return 0;
    case WM_LBUTTONDOWN:
        SetCapture(h);
        point(h, l, x, y);
        g_app.down(x, y);
        applyOpacity(h);
        InvalidateRect(h, nullptr, FALSE);
        return 0;
    case WM_LBUTTONUP: {
        point(h, l, x, y);
        const Action a = g_app.up(x, y);
        ReleaseCapture();
        if (a == Action::Close) { DestroyWindow(h); return 0; }
        if (a == Action::Resize) resize(h);
        if (a == Action::OnTop) { applyOnTop(h); saveSettings(h); }
        if (a == Action::Opacity) { applyOpacity(h); saveSettings(h); }
        InvalidateRect(h, nullptr, FALSE);
        return 0;
    }
    case WM_CAPTURECHANGED:
        g_app.cancel();
        InvalidateRect(h, nullptr, FALSE);
        return 0;
    case WM_MOUSEWHEEL:
        g_app.wheel(GET_WHEEL_DELTA_WPARAM(w) / (float)WHEEL_DELTA);
        InvalidateRect(h, nullptr, FALSE);
        return 0;
    case WM_DPICHANGED: {
        const RECT* r = (const RECT*)l;
        discard();
        const float s = HIWORD(w) / 96.0f;
        SetWindowPos(h, nullptr, r->left, r->top, (int)(g_app.width() * s + .5f), (int)(g_app.height() * s + .5f),
                     SWP_NOZORDER | SWP_NOACTIVATE);
        applyShape(h);
        InvalidateRect(h, nullptr, FALSE);
        return 0;
    }
    case WM_ENDSESSION: if (w) saveSettings(h); return 0;
    case WM_DESTROY: saveSettings(h); PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(h, msg, w, l);
}

static HRESULT shot(const wchar_t* path, float scale) {
    IWICBitmap* bmp = nullptr;
    ID2D1RenderTarget* rt = nullptr;
    Skin skin;
    IWICStream* stream = nullptr;
    IWICBitmapEncoder* enc = nullptr;
    IWICBitmapFrameEncode* frame = nullptr;
    HRESULT hr = g_wic->CreateBitmap((UINT)((PANEL_W + 17) * scale + .5f), (UINT)(400 * scale + .5f), GUID_WICPixelFormat32bppPBGRA, WICBitmapCacheOnDemand, &bmp);
    if (SUCCEEDED(hr)) hr = g_d2d->CreateWicBitmapRenderTarget(bmp, D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT, D2D1::PixelFormat(), 96 * scale, 96 * scale), &rt);
    if (SUCCEEDED(hr)) hr = skin.load(rt, g_wic);
    if (SUCCEEDED(hr)) {
        rt->BeginDraw();
        rt->Clear(D2D1::ColorF(0xffffff));
        rt->SetTransform(D2D1::Matrix3x2F::Translation(8, 8));  // same margin as the browser page
        DrawCalculator(rt, g_dw, skin, UiState{&g_app, 0});
        hr = rt->EndDraw();
    }
    if (SUCCEEDED(hr)) hr = g_wic->CreateStream(&stream);
    if (SUCCEEDED(hr)) hr = stream->InitializeFromFilename(path, GENERIC_WRITE);
    if (SUCCEEDED(hr)) hr = g_wic->CreateEncoder(GUID_ContainerFormatPng, nullptr, &enc);
    if (SUCCEEDED(hr)) hr = enc->Initialize(stream, WICBitmapEncoderNoCache);
    if (SUCCEEDED(hr)) hr = enc->CreateNewFrame(&frame, nullptr);
    if (SUCCEEDED(hr)) hr = frame->Initialize(nullptr);
    if (SUCCEEDED(hr)) hr = frame->WriteSource(bmp, nullptr);
    if (SUCCEEDED(hr)) hr = frame->Commit();
    if (SUCCEEDED(hr)) hr = enc->Commit();
    if (frame) frame->Release();
    if (enc) enc->Release();
    if (stream) stream->Release();
    skin.release();
    if (rt) rt->Release();
    if (bmp) bmp->Release();
    return hr;
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, PWSTR, int show) {
    auto aware = (BOOL(WINAPI*)(HANDLE))(void*)GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetProcessDpiAwarenessContext");
    if (aware) aware((HANDLE)-4);  // per monitor v2
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &g_d2d)) ||
        FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), (IUnknown**)&g_dw)) ||
        FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&g_wic))))
        return 1;

    int argc = 0;
    wchar_t** argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (argc >= 3 && argc <= 5 && wcscmp(argv[1], L"--shot") == 0) {
        const std::wstring mode = argc >= 4 ? argv[3] : L"main";
        const float scale = argc == 5 ? (float)_wtof(argv[4]) : 1.0f;
        Target seven{Part::Key, 0};
        for (const Box& box : BOXES) {
            if (keyName(box.id) == "7") break;
            ++seven.index;
        }
        if (mode == L"help") g_app.help = true;
        else if (mode == L"mini") g_app.mini = true;
        else if (mode == L"rad") g_app.degrees = false;
        else if (mode == L"hover") g_app.hover = seven;
        else if (mode == L"press") g_app.hover = g_app.pressed = seven;
        else if (mode != L"main") return 3;
        if (!(scale >= 0.5f && scale <= 4)) return 3;
        return FAILED(shot(argv[2], scale)) ? 2 : 0;
    }

    const Settings saved = loadSettings();
    g_app.onTop = saved.onTop;
    g_app.opacityOn = saved.opacityOn;
    g_app.opacity[0] = saved.calcOpacity;
    g_app.opacity[1] = saved.widgetOpacity;

    WNDCLASSW wc{};
    wc.lpfnWndProc = proc;
    wc.hInstance = inst;
    wc.hIcon = LoadIconW(inst, (LPCWSTR)1);  // app.rc
    wc.hCursor = LoadCursorW(nullptr, (LPCWSTR)IDC_ARROW);
    wc.lpszClassName = L"GATECalculator";
    RegisterClassW(&wc);
    HWND h = CreateWindowExW(WS_EX_APPWINDOW, wc.lpszClassName, L"GATE Calculator",
        WS_POPUP | WS_SYSMENU | WS_MINIMIZEBOX, 0, 0, 10, 10, nullptr, nullptr, inst, nullptr);
    if (!h) return 1;

    // Use the saved position only if the header would still be on a screen.
    bool restore = false;
    if (saved.hasPosition) {
        const RECT header{saved.x, saved.y, saved.x + 200, saved.y + 39};
        restore = MonitorFromRect(&header, MONITOR_DEFAULTTONULL) != nullptr;
    }
    if (restore)  // move first, so the size is worked out with that monitor's DPI
        SetWindowPos(h, nullptr, saved.x, saved.y, 10, 10, SWP_NOZORDER | SWP_NOACTIVATE);
    const SIZE z = pixelSize(h);
    MONITORINFO mi{sizeof mi, {}, {}, 0};
    GetMonitorInfoW(MonitorFromWindow(h, MONITOR_DEFAULTTOPRIMARY), &mi);
    const RECT work = mi.rcWork;
    int left = (work.left + work.right - z.cx) / 2, top = (work.top + work.bottom - z.cy) / 2;
    if (restore) {
        left = saved.x;
        top = saved.y;
        if (left + z.cx > work.right) left = work.right - z.cx;
        if (top + z.cy > work.bottom) top = work.bottom - z.cy;
        if (left < work.left) left = work.left;
        if (top < work.top) top = work.top;
    }
    SetWindowPos(h, nullptr, left, top, z.cx, z.cy, SWP_NOZORDER);
    applyShape(h);
    applyOnTop(h);
    applyOpacity(h);
    ShowWindow(h, show);
    for (MSG m; GetMessageW(&m, nullptr, 0, 0) > 0;) { TranslateMessage(&m); DispatchMessageW(&m); }
    discard();
    return 0;
}
