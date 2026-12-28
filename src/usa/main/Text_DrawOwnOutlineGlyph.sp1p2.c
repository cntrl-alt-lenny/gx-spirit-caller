#include "../game/text.h"

typedef struct { u32 rows[8]; } Tile;

/* Glyph sheets per size: [0] half width, [1] full width. */
extern u32 gTextGlyphSheets8[];      /*  8 pixels */
extern u32 gTextOwnGlyphs10[];      /* 10 pixels */
extern u32 gOwnGlyphSheets12[];      /* 12 pixels */
extern u32 gOwnGlyphSheets16[];      /* 16 pixels */
typedef void (*BlitGlyph)(u32 src, int x, int y, int count, int stride, Tile *dst, int step);
extern void Text_BlitOwnOutline(u32 src, int x, int y, int size, int tilesPerRow, Tile *dst,
        int rowBytes);

/* Position of a Shift-JIS code in the font: 188 glyphs per lead byte, with
 * the unused trail byte 0x7f skipped. */
static inline int glyphOffset(int code, int firstLead, int offset) {
    int lead = (u8)((u16)code >> 8);
    int trail = (u8)code;

    return (lead - firstLead) * 188 + (trail + offset) - (trail >> 7);
}

static inline int glyphIndex(int code) {
    if (code < 0x8840) {
        return glyphOffset(code, 0x81, -0x40);
    } else if (code < 0x989f) {
        return glyphOffset(code, 0x88, 0x252);
    } else if (code < 0xe040) {
        return glyphOffset(code, 0x98, 0xde7);
    } else {
        return glyphOffset(code, 0xe0, 0x13c7);
    }
}

static inline void drawGlyph(TextState *text, int code, Tile *dst, int x, int y,
    int size, BlitGlyph blit) {
    int half = gTextSettings.halfWidth;
    int glyphBytes;
    int rowBytes;
    u32 src;

    if (code < 0x80) {
        half = 1;
    }
    switch (size) {
    case 8:
        glyphBytes = 8;
        src = gTextGlyphSheets8[1 - half];
        rowBytes = 1;
        break;
    case 10:
        glyphBytes = 20 >> half;
        src = gTextOwnGlyphs10[1 - half];
        rowBytes = 2 >> half;
        break;
    case 12:
        glyphBytes = 24 >> half;
        src = gOwnGlyphSheets12[1 - half];
        rowBytes = 2 >> half;
        break;
    case 16:
        glyphBytes = 32 >> half;
        src = gOwnGlyphSheets16[1 - half];
        rowBytes = 2 >> half;
        break;
    default:
        return;
    }
    if (half) {
        src += glyphBytes * code;
    } else {
        src += glyphBytes * glyphIndex(code);
    }
    blit(src, x, y, size, text->width, dst, rowBytes);
}

void Text_DrawOwnOutlineGlyph(TextState *text, int code, char *dst, int x, int y, int size) {
    drawGlyph(text, code, (Tile *)dst, x, y, size, Text_BlitOwnOutline);
}
