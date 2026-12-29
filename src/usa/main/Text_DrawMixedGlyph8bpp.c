#include "../game/glyph_tiles.h"
#include "../game/text.h"

void Text_DrawMixedGlyph8bpp(TextState *text, int code, char *tiles, int x, int y, int size) {
    if (code < 0x80) {
        Text_DrawHalfWidthGlyph8bpp(text, code, tiles, x, y, size);
    } else {
        Text_BlitGlyph8bpp((u32)Text_GetFullWidthGlyph(code, size), x, y, size,
            gTextSettings.colour, text->width, (GlyphTile8 *)tiles, size / 2);
    }
}
