#include "game/glyph_tiles.h"
#include "../game/text.h"

extern void Text_DrawHalfWidthGlyph4bpp(TextState *text, int code, char *tiles, int x, int y, int size);
/* Fetch a full-width glyph from the sheet or the file cache. */
extern u8 *Text_GetFullWidthGlyph(int code, int size);
/* Copy the glyph into the destination tiles. */
extern void Text_BlitGlyph4bpp(u32 src, int x, int y, int size, int tilesPerRow,
    GlyphTile4 *dst, u32 rowBytes);

void Text_DrawMixedGlyph4bpp(TextState *text, int code, char *tiles, int x, int y, int size) {
    if (code < 0x80) {
        Text_DrawHalfWidthGlyph4bpp(text, code, tiles, x, y, size);
    } else {
        Text_BlitGlyph4bpp((u32)Text_GetFullWidthGlyph(code, size), x, y, size,
                text->width, (GlyphTile4 *)tiles, size / 2);
    }
}
