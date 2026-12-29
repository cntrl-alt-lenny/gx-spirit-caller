#include "../game/glyph_tiles.h"
#include "../game/text.h"

void Text_DrawMixedGlyph4bpp(TextState *text, int code, char *tiles, int x, int y, int size) {
    if (code < 0x80) {
        Text_DrawHalfWidthGlyph4bpp(text, code, tiles, x, y, size);
    } else {
        Text_BlitGlyph4bpp((u32)Text_GetFullWidthGlyph(code, size), x, y, size,
                text->width, (GlyphTile4 *)tiles, size / 2);
    }
}
