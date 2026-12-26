#pragma once
#include <d2d1.h>
#include <dwrite.h>
#include <wincodec.h>
#include "controller.h"

struct UiState {
    const Controller* c;
    float memoryAlpha = 0;
};

// The captured face of the original page (skin_gen.h) as bitmaps for one render target.
struct Skin {
    ID2D1Bitmap* part[8] = {};
    float scale = 1;
    HRESULT load(ID2D1RenderTarget* rt, IWICImagingFactory* wic);
    void release();
    bool ready() const { return part[0] != nullptr; }
};

// Draws the calculator with its top-left corner at (0,0), in CSS pixels (= DIPs).
void DrawCalculator(ID2D1RenderTarget* rt, IDWriteFactory* dw, const Skin& skin, const UiState& s);
