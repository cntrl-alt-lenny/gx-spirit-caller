#include "ov004_wifi.h"

typedef struct {
    u16 lo;
    u16 defaultIndex;
} FontInfo;

typedef struct {
    s8 left;
    u8 width;
    s8 advance;
} CharWidths;

extern u16 NNS_G2dFontFindGlyphIndex(Font *font, u32 key);
extern void *NNS_G2dFontGetCharWidthsFromIndex(Font *font, u32 index);

static inline CharWidths *GetWidths(Font *font, u16 ch) {
    u16 index = NNS_G2dFontFindGlyphIndex(font, ch);
    if (index == 0xffff) {
        index = ((FontInfo *)font->resource)->defaultIndex;
    }
    return NNS_G2dFontGetCharWidthsFromIndex(font, index);
}

void func_ov004_021fec64(UiCanvas *dst, int x, int y, int color, int pitch, const u16 *str, int fontNo) {
    while (*str != 0) {
        Font *font = &data_ov004_02293a24->fonts[fontNo];
        CharWidths *w = GetWidths(font, *str);
        int width = font->unk_08 ? w->left + w->width : w->advance;
        func_ov004_021fed2c(&dst->canvas, x + ((pitch - width) >> 1), y, color, *str, fontNo);
        x += pitch;
        str++;
    }
}
