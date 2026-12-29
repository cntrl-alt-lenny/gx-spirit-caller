#include "game/glyph_tiles.h"
#include "../game/text.h"

extern void Text_DrawHalfWidthGlyph8bpp(TextState *text, int code, char *tiles, int x, int y, int size);
/* Fetch a full-width glyph from the sheet or the file cache. */
extern u8 *Text_GetFullWidthGlyph(int code, int size);
/* Copy the glyph into the destination tiles. */
extern void Text_BlitGlyph8bpp(u32 src, int x, int y, int size, u32 paletteIndex, int tilesPerRow,
    GlyphTile8 *dst, int rowBytes);

void Text_DrawMixedGlyph8bpp(TextState *text, int code, char *tiles, int x, int y, int size) {
    if (code < 0x80) {
        Text_DrawHalfWidthGlyph8bpp(text, code, tiles, x, y, size);
    } else {
        Text_BlitGlyph8bpp((u32)Text_GetFullWidthGlyph(code, size), x, y, size,
            gTextSettings.colour, text->width, (GlyphTile8 *)tiles, size / 2);
    }
}
