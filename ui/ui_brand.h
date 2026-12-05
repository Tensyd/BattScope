#ifndef BATTSCOPE_UI_BRAND_H
#define BATTSCOPE_UI_BRAND_H

#include "ui_internal.h"

namespace battscope_ui {

/**
 * Draw the BattScope wordmark fitted inside `bounds` (left-aligned, vertically centered).
 *
 * `progress` in [0.0f .. 1.0f] drives the entrance animation: the text fades in while
 * sliding a few pixels into place.
 */
void DrawBattScopeWordmark(
    ID2D1Factory *factory,
    ID2D1RenderTarget *rt,
    const D2D1_RECT_F &bounds,
    bool is_dark,
    float progress,
    float alpha
);

/**
 * Draw the standalone BattScope mark (reticle ring + sight ticks + battery cell)
 * centered at `(cx, cy)` with outer radius `radius` and a transparent background.
 *
 * Set `compact_tray = true` for crisp taskbar-optimized proportions/contrast,
 * or `false` for the panel empty state, which also draws the battery cell.
 */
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
);

} /* namespace battscope_ui */

#endif /* BATTSCOPE_UI_BRAND_H */
