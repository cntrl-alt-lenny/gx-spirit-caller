#include "game/tile_surface.h"
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef unsigned char u8;

extern u16 NNS_G2dFontFindGlyphIndex(G2dFont *o, u32 key);
extern s8 *NNS_G2dFontGetCharWidthsFromIndex(G2dFont *o, u32 key);

int NNS_G2dCharCanvasDrawChar(TileSurface *charCanvas, G2dFont *font, int x, int y, int colour, u16 key) {
    Glyph out;
    u16 idx = NNS_G2dFontFindGlyphIndex(font, key);

    if (idx == 0xffff) {
        idx = font->info->fallback;
    }
    out.widths = NNS_G2dFontGetCharWidthsFromIndex(font, idx);
    out.bits = font->info->cells->data + idx * font->info->cells->stride;
    charCanvas->draw(charCanvas, font, x + out.widths[0], y, colour, &out);
    if (font->oldFormat != 0) {
        return out.widths[0] + (u8)out.widths[1];
    }
    return out.widths[2];
}
