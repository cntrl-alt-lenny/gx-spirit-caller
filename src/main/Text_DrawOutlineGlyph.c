#include "game/glyph_tiles.h"
#include "game/text.h"

/* A code below 0x80, or any code in half-width mode, comes from the half-width font of the size
 * (8 to 14; other sizes draw nothing); the others are full-width glyphs. */
void Text_DrawOutlineGlyph(TextState *text, int code, char *tiles, int x, int y, int size) {
    int glyphBytes;
    int rowBytes;
    char *base = 0;

    if (gTextSettings.halfWidth != 0 || code < 0x80) {
        /* A half-width glyph of size n is n rows of n / 2 bytes. */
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
        }
        if (base == 0) {
            return;
        }
        Text_BlitOutlineMask((u32)(base + glyphBytes * code), x, y, size, text->width,
                (GlyphTile4 *)tiles, rowBytes);
    } else {
        Text_BlitOutlineMask((u32)Text_GetFullWidthGlyph(code, size), x, y, size,
                text->width, (GlyphTile4 *)tiles, size / 2);
    }
}
