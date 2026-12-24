typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { u32 rows[8]; } Tile;

extern int gTextSettings[];      /* [0]: draw with the half-width font */
/* Glyph sheets per size: [0] half width, [1] full width. */
extern u32 data_02102c4c[];      /*  8 pixels */
extern u32 data_02102c54[];      /* 10 pixels */
extern u32 data_02102c5c[];      /* 12 pixels */
extern u32 data_02102c64[];      /* 16 pixels */
typedef void (*BlitGlyph)(u32 src, int x, int y, int count, int stride, Tile *dst, int step);
extern void func_02002fdc(u32 src, int x, int y, int count, int stride, Tile *dst, int step);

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

static inline void drawGlyph(int *stride, int code, Tile *dst, int x, int y, int size, BlitGlyph blit) {
    int half = gTextSettings[0];
    int glyphBytes;
    int rowBytes;
    u32 src;

    if (code < 0x80) {
        half = 1;
    }
    switch (size) {
    case 8:
        glyphBytes = 8;
        src = data_02102c4c[1 - half];
        rowBytes = 1;
        break;
    case 10:
        glyphBytes = 20 >> half;
        src = data_02102c54[1 - half];
        rowBytes = 2 >> half;
        break;
    case 12:
        glyphBytes = 24 >> half;
        src = data_02102c5c[1 - half];
        rowBytes = 2 >> half;
        break;
    case 16:
        glyphBytes = 32 >> half;
        src = data_02102c64[1 - half];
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
    blit(src, x, y, size, *stride, dst, rowBytes);
}

void func_020035c8(int *stride, int code, int dst, int x, int y, int size) {
    drawGlyph(stride, code, (Tile *)dst, x, y, size, func_02002fdc);
}
