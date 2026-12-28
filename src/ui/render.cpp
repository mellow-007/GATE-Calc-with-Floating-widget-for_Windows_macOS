#include "render.h"
#include <cmath>
#include <string>
#ifdef LAYOUT_2027
#include "help_gen_2027.h"
#else
#include "help_gen.h"
#endif
#ifdef LAYOUT_2027
#include "skin_gen_2027.h"
#else
#include "skin_gen.h"
#endif

namespace {
D2D1_RECT_F rf(float x, float y, float w, float h) { return D2D1::RectF(x, y, x + w, y + h); }

struct Painter {
    ID2D1RenderTarget* rt;
    IDWriteFactory* dw;
    ID2D1SolidColorBrush* brush = nullptr;

    void colour(unsigned rgb, float a = 1) { brush->SetColor(D2D1::ColorF(rgb, a)); }
    void fill(D2D1_RECT_F r, unsigned rgb, float radius = 0) {
        colour(rgb);
        rt->FillRoundedRectangle(D2D1::RoundedRect(r, radius, radius), brush);
    }
    void text(const wchar_t* s, size_t n, D2D1_RECT_F r, float size, bool bold, unsigned rgb,
              DWRITE_TEXT_ALIGNMENT align) {
        IDWriteTextFormat* f = nullptr;
        if (FAILED(dw->CreateTextFormat(L"Arial", nullptr,
                bold ? DWRITE_FONT_WEIGHT_BOLD : DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                DWRITE_FONT_STRETCH_NORMAL, size, L"en-us", &f))) return;
        f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        f->SetTextAlignment(align);
        colour(rgb);
        rt->DrawText(s, (UINT32)n, f, r, brush);
        f->Release();
    }
    // Text in the current brush colour (used for the fading "M").
    void glyphs(const wchar_t* s, D2D1_RECT_F r, float size) {
        IDWriteTextFormat* f = nullptr;
        if (FAILED(dw->CreateTextFormat(L"Arial", nullptr, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                DWRITE_FONT_STRETCH_NORMAL, size, L"en-us", &f))) return;
        rt->DrawText(s, (UINT32)wcslen(s), f, r, brush);
        f->Release();
    }
};

// Draws the part of a captured image that covers `region`. origin is where the image's top-left corner belongs.
void blit(Painter& p, const Skin& k, SkinPart part, Rc region, float ox = 0, float oy = 0) {
    ID2D1Bitmap* bmp = k.part[part];
    const float s = k.scale;
    const D2D1_SIZE_U size = bmp->GetPixelSize();
    const float l = std::floor((region.x - ox) * s), t = std::floor((region.y - oy) * s);
    const float r = std::fmin((float)size.width, std::ceil((region.x + region.w - ox) * s));
    const float b = std::fmin((float)size.height, std::ceil((region.y + region.h - oy) * s));
    float dpiX, dpiY;
    p.rt->GetDpi(&dpiX, &dpiY);
    const bool exact = std::fabs(dpiX / 96 - s) < 0.001f;  // one image pixel per screen pixel
    p.rt->DrawBitmap(bmp, D2D1::RectF(ox + l / s, oy + t / s, ox + r / s, oy + b / s), 1,
                     exact ? D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR : D2D1_BITMAP_INTERPOLATION_MODE_LINEAR,
                     D2D1::RectF(l, t, r, b));
}

void drawDisplays(Painter& p, const UiState& s) {
    const Engine& engine = s.c->engine;
    for (const Box& b : BOXES) {  // right aligned: 1px border + 5px padding
        const std::string id = b.id;
        const std::string* value = id == "keyPad_UserInput" ? &engine.entry()
                                 : id == "keyPad_UserInput1" ? &engine.expression() : nullptr;
        if (!value) continue;
        const std::wstring w(value->begin(), value->end());  // engine output is ASCII
        p.rt->PushAxisAlignedClip(rf(b.r.x + 1, b.r.y + 1, b.r.w - 2, b.r.h - 4), D2D1_ANTIALIAS_MODE_ALIASED);
        p.text(w.c_str(), w.size(), rf(b.r.x + b.r.w - 6 - 4000, b.r.y + (30 - DISPLAY_TEXT * 1.4f) / 2, 4000, b.r.h), DISPLAY_TEXT, false, 0x000000,
               DWRITE_TEXT_ALIGNMENT_TRAILING);
        p.rt->PopAxisAlignedClip();
    }
    if (s.memoryAlpha > 0) {
        p.colour(0x000000, s.memoryAlpha);
        p.glyphs(L"M", rf(R_MEMORY.x, R_MEMORY.y, 30, 20), 13);
    }
}

// The face already shows every key at rest; only changed areas are drawn over it.
void drawKeypad(Painter& p, const Skin& k, const UiState& s) {
    const Controller& c = *s.c;
    if (c.hover.part == Part::Key && c.pressed.part != Part::Key) blit(p, k, SKIN_HOVER, BOXES[c.hover.index].r);
    if (c.pressed.part == Part::Key) blit(p, k, SKIN_PRESS, BOXES[c.pressed.index].r);
    if (!c.degrees) blit(p, k, SKIN_RAD, {SKIN_RAD_X, SKIN_RAD_Y, SKIN_RAD_W, SKIN_RAD_H}, SKIN_RAD_X, SKIN_RAD_Y);
}

void drawHelp(Painter& p, const UiState& s) {
    const Controller& c = *s.c;
    const float ox = R_HELPVIEW.x, oy = R_HELPVIEW.y - c.scroll;
    p.rt->PushAxisAlignedClip(rf(R_HELPVIEW.x, R_HELPVIEW.y, R_HELPVIEW.w, R_HELPVIEW.h), D2D1_ANTIALIAS_MODE_ALIASED);

    // "Always on top" row and switch.
    const float sy = R_SWITCH.y - c.scroll;
    p.fill(rf(R_SWITCH.x, sy, R_SWITCH.w, R_SWITCH.h), 0xaaaaaa, 4);
    p.fill(rf(R_SWITCH.x + 1, sy + 1, R_SWITCH.w - 2, R_SWITCH.h - 2), 0xf1f1f1, 3);
    p.text(L"Always on top", 13, rf(R_SWITCH.x + 11, sy + 8, 200, 20), 12, true, 0x000000,
           DWRITE_TEXT_ALIGNMENT_LEADING);
    p.fill(rf(R_SWITCH.x + 368 + DX, sy + 7, 36, 18), c.onTop ? 0x2ecc71 : 0x999999, 9);
    p.colour(0xffffff);
    p.rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(R_SWITCH.x + (c.onTop ? 395.0f + DX : 377.0f + DX), sy + 16), 7, 7), p.brush);

    // Opacity box: on/off switch and one slider each for the calculator and the widget.
    const float by = R_OPACITY.y - c.scroll;
    p.fill(rf(R_OPACITY.x, by, R_OPACITY.w, 94), 0xaaaaaa, 4);
    p.fill(rf(R_OPACITY.x + 1, by + 1, R_OPACITY.w - 2, 92), 0xf1f1f1, 3);
    p.text(L"Adjust opacity", 14, rf(R_OPACITY.x + 11, by + 8, 200, 20), 12, true, 0x000000,
           DWRITE_TEXT_ALIGNMENT_LEADING);
    p.fill(rf(R_OPACITY.x + 368 + DX, by + 7, 36, 18), c.opacityOn ? 0x2ecc71 : 0x999999, 9);
    p.colour(0xffffff);
    p.rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(R_OPACITY.x + (c.opacityOn ? 395.0f + DX : 377.0f + DX), by + 16), 7, 7), p.brush);
    const wchar_t* names[] = {L"Calculator", L"Widget"};
    for (int i = 0; i < 2; ++i) {
        const Rc& r = R_SLIDERS[i];
        const float mid = r.y + r.h / 2 - c.scroll;
        const float done = r.w * (c.opacity[i] - MIN_OPACITY) / (100 - MIN_OPACITY);
        const unsigned ink = c.opacityOn ? 0x000000 : 0x999999;
        const std::wstring value = std::to_wstring(c.opacity[i]) + L"%";
        p.text(names[i], wcslen(names[i]), rf(R_OPACITY.x + 11, mid - 8, 120, 20), 12, false, ink,
               DWRITE_TEXT_ALIGNMENT_LEADING);
        p.text(value.c_str(), value.size(), rf(r.x + r.w + 10, mid - 8, 40, 20), 12, false, ink,
               DWRITE_TEXT_ALIGNMENT_LEADING);
        p.fill(rf(r.x, mid - 2, r.w, 4), 0xcccccc, 2);
        p.fill(rf(r.x, mid - 2, done, 4), c.opacityOn ? 0x4286f3 : 0xaaaaaa, 2);
        p.colour(c.opacityOn ? 0x4286f3 : 0xaaaaaa);
        p.rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(r.x + done, mid), 7, 7), p.brush);
    }

    const float ty = oy + SWITCH_SPACE;
    for (const HelpLine& l : HELP_LINES) {
        const float y = ty + l.y * HELP_GAP, x = ox + 10 + (l.x - 10) * HELP_FONT;
        if (y + l.h < R_HELPVIEW.y || y > R_HELPVIEW.y + R_HELPVIEW.h) continue;
        p.text(l.text, wcslen(l.text), rf(x, y - 0.5f, l.w + 60, l.h + 8), l.size * HELP_FONT, l.bold, l.color,
               DWRITE_TEXT_ALIGNMENT_LEADING);
        if (l.underline) p.fill(rf(x, y + l.h - 2, l.w * HELP_FONT, 1), l.color);
    }
    // Credits, in the blank space at the end of the original help text.
    const wchar_t* credits[] = {L"Original calculator design: TCS iON.",
                                L"App icon: Calculator icons created by Icon Place - Flaticon."};
    for (int i = 0; i < 2; ++i)
        p.text(credits[i], wcslen(credits[i]), rf(ox + 10, ty + 722 * HELP_GAP + 16.0f * i, HELP_VIEW_W - 20, 20), 10, false,
               0x555555, DWRITE_TEXT_ALIGNMENT_LEADING);
    p.colour(0x000000);
    for (const Bullet& b : HELP_BULLETS)
        p.rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(ox + 10 + (b.x - 10) * HELP_FONT, ty + (b.y - 7) * HELP_GAP + 7), 2.5f, 2.5f), p.brush);
    p.rt->PopAxisAlignedClip();

    const Rc t = c.thumbRect();
    const bool active = c.pressed.part == Part::ScrollThumb || c.hover.part == Part::ScrollThumb;
    p.fill(rf(R_SCROLL.x, R_SCROLL.y, R_SCROLL.w, R_SCROLL.h), 0xcccccc, 4);
    p.fill(rf(t.x, t.y, t.w, t.h), active ? 0x777777 : 0x999999, 4);
}
HRESULT decode(ID2D1RenderTarget* rt, IWICImagingFactory* wic, const SkinData& src, ID2D1Bitmap** out) {
    IWICStream* stream = nullptr;
    IWICBitmapDecoder* dec = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICFormatConverter* conv = nullptr;
    HRESULT hr = wic->CreateStream(&stream);
    if (SUCCEEDED(hr)) hr = stream->InitializeFromMemory(const_cast<BYTE*>(src.data), src.size);
    if (SUCCEEDED(hr)) hr = wic->CreateDecoderFromStream(stream, nullptr, WICDecodeMetadataCacheOnLoad, &dec);
    if (SUCCEEDED(hr)) hr = dec->GetFrame(0, &frame);
    if (SUCCEEDED(hr)) hr = wic->CreateFormatConverter(&conv);
    if (SUCCEEDED(hr)) hr = conv->Initialize(frame, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone,
                                             nullptr, 0, WICBitmapPaletteTypeCustom);
    // 96 DPI, so that source rectangles are in image pixels.
    if (SUCCEEDED(hr)) hr = rt->CreateBitmapFromWicBitmap(conv, D2D1::BitmapProperties(
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96, 96), out);
    if (conv) conv->Release();
    if (frame) frame->Release();
    if (dec) dec->Release();
    if (stream) stream->Release();
    return hr;
}
}  // namespace

void Skin::release() {
    for (ID2D1Bitmap*& b : part)
        if (b) { b->Release(); b = nullptr; }
}

// Picks the smallest captured scale that is at least the screen's (so it is never stretched up to 200%).
HRESULT Skin::load(ID2D1RenderTarget* rt, IWICImagingFactory* wic) {
    float dpiX, dpiY;
    rt->GetDpi(&dpiX, &dpiY);
    int i = 0;
    while (i < SKIN_COUNT - 1 && SKIN_SCALES[i] < dpiX / 96 - 0.001f) ++i;
    scale = SKIN_SCALES[i];
    for (int n = 0; n < SKIN_PARTS; ++n) {
        const HRESULT hr = decode(rt, wic, SKINS[i][n], &part[n]);
        if (FAILED(hr)) { release(); return hr; }
    }
    return S_OK;
}

void DrawCalculator(ID2D1RenderTarget* rt, IDWriteFactory* dw, const Skin& k, const UiState& s) {
    Painter p{rt, dw};
    if (FAILED(rt->CreateSolidColorBrush(D2D1::ColorF(0), &p.brush))) return;
    const Controller& c = *s.c;
    const Rc all{0, 0, c.width(), c.height()};

    if (c.mini) {
        blit(p, k, SKIN_MINI, all);
    } else if (c.help) {
        blit(p, k, SKIN_HELP, all);
        if (c.hover.part == Part::Help) blit(p, k, SKIN_HELPHOVER, R_HELP);
        drawHelp(p, s);
    } else {
        blit(p, k, SKIN_MAIN, all);
        if (c.hover.part == Part::Help) blit(p, k, SKIN_HOVER, R_HELP);
        drawKeypad(p, k, s);
        drawDisplays(p, s);
    }
    p.brush->Release();
}
