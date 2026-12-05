#ifndef BATTSCOPE_UI_FONTS_H
#define BATTSCOPE_UI_FONTS_H

#include "ui_internal.h"

namespace battscope_ui {

/* Load private Anthropic Serif Web + Noto Serif SC fonts into DirectWrite & GDI. */
bool FontsInit();
void FontsShutdown();

/* Create an IDWriteTextFormat using Anthropic Serif Web for Latin/Digits and
 * Noto Serif SC (思源宋体) for CJK via DirectWrite IDWriteFontFallback. */
bool CreateBattScopeTextFormat(
    IDWriteFactory *dwrite,
    DWRITE_FONT_WEIGHT weight,
    float font_size,
    DWRITE_TEXT_ALIGNMENT text_align,
    DWRITE_FONT_STRETCH stretch,
    bool add_ellipsis,
    ComPtr<IDWriteTextFormat> &out
);

/* Create a crisp DirectWrite format specifically tuned for bold Anthropic Serif digits. */
bool CreateBattScopeDigitFormat(
    IDWriteFactory *dwrite,
    DWRITE_FONT_WEIGHT weight,
    float font_size,
    ComPtr<IDWriteTextFormat> &out
);

/* Primary GDI font family name for native child EDIT controls. */
const wchar_t *GetEditControlFontFamily();
/* Script-aware GDI font family matching DirectWrite primary/fallback for inline EDIT controls. */
const wchar_t *GetEditControlFontFamilyForText(const wchar_t *text);

} /* namespace battscope_ui */

#endif /* BATTSCOPE_UI_FONTS_H */
