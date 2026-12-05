#include "ui_brand.h"

/*
 * BattScope brand mark.
 *
 * A uniform reticle ring with four sight ticks and a battery cell in the middle.
 * Everything is drawn from primitives in a normalised space, so the mark stays crisp
 * from a 16 px tray icon up to the About sheet without shipping bitmaps.
 *
 * This file intentionally contains no geometry from the upstream project: the fork
 * replaces the original O-ring/star artwork as required by TRADEMARK.md.
 */

namespace battscope_ui {

/* One shared DWrite factory. The build disables thread-safe statics, so this is a plain
 * pointer initialised on the UI thread; the wordmark is only ever drawn from there. */
static IDWriteFactory *g_dwrite_factory = nullptr;

static IDWriteFactory *SharedDWriteFactory() {
    if (!g_dwrite_factory) {
        IDWriteFactory *created = nullptr;
        if (SUCCEEDED(DWriteCreateFactory(
                DWRITE_FACTORY_TYPE_SHARED,
                __uuidof(IDWriteFactory),
                reinterpret_cast<IUnknown **>(&created)))) {
            g_dwrite_factory = created;
        }
    }
    return g_dwrite_factory;
}

static D2D1_COLOR_F InkColor(bool is_dark, float alpha) {
    return is_dark ? HexColor(0xFFFFFF, 0.97f * alpha) : HexColor(0x0F172A, 0.95f * alpha);
}

static D2D1_COLOR_F AccentColor(bool is_dark, float alpha) {
    return is_dark ? HexColor(0x60A5FA, 0.95f * alpha) : HexColor(0x2563EB, 0.95f * alpha);
}

static D2D1_MATRIX_3X2_F MultiplyMatrix(const D2D1_MATRIX_3X2_F &a, const D2D1_MATRIX_3X2_F &b) {
    D2D1_MATRIX_3X2_F r = {};
    r._11 = a._11 * b._11 + a._12 * b._21;
    r._12 = a._11 * b._12 + a._12 * b._22;
    r._21 = a._21 * b._11 + a._22 * b._21;
    r._22 = a._21 * b._12 + a._22 * b._22;
    r._31 = a._31 * b._11 + a._32 * b._21 + b._31;
    r._32 = a._31 * b._12 + a._32 * b._22 + b._32;
    return r;
}

/* Reticle ring + four sight ticks around (cx, cy). */
static void DrawReticle(
    ID2D1RenderTarget *rt,
    ID2D1SolidColorBrush *ink,
    float cx,
    float cy,
    float radius,
    float ring_ratio,
    float stroke,
    float tick_inner_ratio,
    float tick_scale
) {
    float ring = radius * ring_ratio;
    rt->DrawEllipse(MakeEllipse(cx, cy, ring, ring), ink, stroke, nullptr);

    const float inner = radius * tick_inner_ratio;
    const float outer = radius;
    const float tick_stroke = stroke * tick_scale;

    rt->DrawLine(MakePt(cx + inner, cy), MakePt(cx + outer, cy), ink, tick_stroke, nullptr);
    rt->DrawLine(MakePt(cx - inner, cy), MakePt(cx - outer, cy), ink, tick_stroke, nullptr);
    rt->DrawLine(MakePt(cx, cy + inner), MakePt(cx, cy + outer), ink, tick_stroke, nullptr);
    rt->DrawLine(MakePt(cx, cy - inner), MakePt(cx, cy - outer), ink, tick_stroke, nullptr);
}

void DrawBattScopeWordmark(
    ID2D1Factory *factory,
    ID2D1RenderTarget *rt,
    const D2D1_RECT_F &bounds,
    bool is_dark,
    float progress,
    float alpha
) {
    (void)factory;
    if (!rt || alpha <= 0.01f) return;

    const float bw = bounds.right - bounds.left;
    const float bh = bounds.bottom - bounds.top;
    if (bw <= 4.0f || bh <= 4.0f) return;

    IDWriteFactory *dw = SharedDWriteFactory();
    if (!dw) return;

    ComPtr<IDWriteTextFormat> format;
    if (FAILED(dw->CreateTextFormat(
            L"Segoe UI",
            nullptr,
            DWRITE_FONT_WEIGHT_SEMI_BOLD,
            DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL,
            100.0f,
            L"zh-CN",
            format.Put()))) {
        return;
    }
    format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
    format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);

    static const wchar_t kText[] = L"BattScope";
    constexpr UINT32 kTextLength = 9;

    ComPtr<IDWriteTextLayout> layout;
    if (FAILED(dw->CreateTextLayout(
            kText, kTextLength, format.Get(), 4096.0f, 512.0f, layout.Put()))) {
        return;
    }

    DWRITE_TEXT_METRICS metrics = {};
    if (FAILED(layout->GetMetrics(&metrics)) || metrics.width <= 0.0f || metrics.height <= 0.0f) {
        return;
    }

    float scale = bw / metrics.width;
    if (bh / metrics.height < scale) scale = bh / metrics.height;

    const float eased = EaseOutCubic(ClampF(progress, 0.0f, 1.0f));
    const float slide = (1.0f - eased) * 8.0f;

    D2D1_MATRIX_3X2_F previous = {};
    rt->GetTransform(&previous);

    D2D1_MATRIX_3X2_F local = {};
    local._11 = scale;
    local._22 = scale;
    local._31 = bounds.left - metrics.left * scale + slide;
    local._32 = bounds.top + (bh - metrics.height * scale) * 0.5f - metrics.top * scale;

    rt->SetTransform(MultiplyMatrix(local, previous));

    ComPtr<ID2D1SolidColorBrush> brush;
    rt->CreateSolidColorBrush(InkColor(is_dark, alpha * eased), brush.Put());
    if (brush) {
        rt->DrawTextLayout(MakePt(0.0f, 0.0f), layout.Get(), brush.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
    }

    rt->SetTransform(previous);
}

void DrawBattScopeLogo(
    ID2D1Factory *factory,
    ID2D1RenderTarget *rt,
    float cx,
    float cy,
    float radius,
    bool is_dark,
    bool compact_tray,
    float progress,
    float alpha
) {
    (void)factory;
    if (!rt || radius <= 1.0f || alpha <= 0.01f) return;

    const float eased = EaseOutCubic(ClampF(progress, 0.0f, 1.0f));
    const float ink_alpha = alpha * eased;
    if (ink_alpha <= 0.01f) return;

    ComPtr<ID2D1SolidColorBrush> ink;
    rt->CreateSolidColorBrush(InkColor(is_dark, ink_alpha), ink.Put());
    if (!ink) return;

    if (compact_tray) {
        /* Small sizes: heavier stroke, tighter ring, longer ticks. */
        DrawReticle(rt, ink.Get(), cx, cy, radius, 0.64f, radius * 0.20f, 0.80f, 0.85f);
        return;
    }

    DrawReticle(rt, ink.Get(), cx, cy, radius, 0.72f, radius * 0.12f, 0.86f, 0.9f);

    /* Battery cell in the middle, with an accent terminal. */
    const float bw = radius * 0.60f;
    const float bh = radius * 0.30f;
    const float body_stroke = radius * 0.085f;

    D2D1_ROUNDED_RECT body = MakeRoundedRect(
        MakeRect(cx - bw * 0.5f, cy - bh * 0.5f, cx + bw * 0.5f, cy + bh * 0.5f),
        bh * 0.30f,
        bh * 0.30f
    );
    rt->DrawRoundedRectangle(body, ink.Get(), body_stroke, nullptr);

    ComPtr<ID2D1SolidColorBrush> accent;
    rt->CreateSolidColorBrush(AccentColor(is_dark, ink_alpha), accent.Put());
    if (accent) {
        const float nub_w = radius * 0.07f;
        const float nub_h = bh * 0.42f;
        D2D1_ROUNDED_RECT nub = MakeRoundedRect(
            MakeRect(
                cx + bw * 0.5f + body_stroke * 0.5f,
                cy - nub_h * 0.5f,
                cx + bw * 0.5f + body_stroke * 0.5f + nub_w,
                cy + nub_h * 0.5f
            ),
            nub_w * 0.45f,
            nub_w * 0.45f
        );
        rt->FillRoundedRectangle(nub, accent.Get());
    }
}

} /* namespace battscope_ui */
