#include "game/glyph_tiles.h"
#include "../game/text.h"

/* Fetch a full-width glyph from the sheet or the file cache. */
extern u8 *Text_GetFullWidthGlyph(int code, int size);
/* Copy the glyph into the destination tiles. */
extern void Text_BlitShadowMask(u32 src, int x, int y, int size, int tilesPerRow,
    GlyphTile4 *dst, int rowBytes);

void Text_DrawShadowGlyph(TextState *text, int code, char *tiles, int x, int y, int size) {
    int glyphBytes;
    int rowBytes;
    char *base = 0;

    if (gTextSettings.halfWidth != 0 || code < 0x80) {
        switch (size) {
        case 8:
            glyphBytes = 32;
            base = gTextSettings.fonts[0][0] + FONT_HEADER_SIZE;
            rowBytes = 4;
            break;
        case 10:
            glyphBytes = 50;
            base = gTextSettings.fonts[1][0] + FONT_HEADER_SIZE;
            rowBytes = 5;
            break;
        case 12:
            glyphBytes = 72;
            base = gTextSettings.fonts[2][0] + FONT_HEADER_SIZE;
            rowBytes = 6;
            break;
        case 14:
            glyphBytes = 98;
            base = gTextSettings.fonts[3][0] + FONT_HEADER_SIZE;
            rowBytes = 7;
            break;
        case 16:
            glyphBytes = 128;
            base = gTextSettings.fonts[4][0] + FONT_HEADER_SIZE;
            rowBytes = 8;
            break;
        }
        if (base == 0) {
            return;
        }
        Text_BlitShadowMask((u32)(base + glyphBytes * code), x, y, size, text->width,
                (GlyphTile4 *)tiles, rowBytes);
    } else {
        Text_BlitShadowMask((u32)Text_GetFullWidthGlyph(code, size), x, y, size,
                text->width, (GlyphTile4 *)tiles, size / 2);
    }
}
