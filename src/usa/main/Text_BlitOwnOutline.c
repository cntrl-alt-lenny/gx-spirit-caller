#include "../game/display_tables.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct {
    u32 rows[8];
} Tile;

extern struct {
    u32 unused, color1, color2, unused2;
    int mode;
} gTextSettings;

static inline u32 readWord(u32 src) {
    u32 shift = (src & 3) * 8;
    const u32 *p = (const u32 *)(src & ~3);

    return (p[0] >> shift) | (p[1] << (32 - shift));
}

static inline u32 expand(u8 v) {
    u8 high = (v & 0xf0) >> 4;
    u8 low = v & 0xf;

    return gTextNibblePixels[high] | (gTextNibblePixels[low] << 16);
}

static inline u32 mask(u32 v) {
    v |= (v & 0x77777777) + 0x77777777;
    v = 0x77777777 + ((v & 0x88888888) >> 3);
    return v ^ 0x88888888;
}

/* Expand font bits for the offset passes around a glyph. */
void Text_BlitOwnOutline(u32 src, int x, int y, int size, int tilesPerRow, Tile *dst, int rowBytes) {
    u32 colour;
    int shift;
    int row;

    if (gTextSettings.mode != 0) {
        colour = gTextSettings.color1;
    } else {
        colour = gTextSettings.color2;
    }
    shift = (x & 7) * 4;
    if (size + (x & 7) >= 16) {
        for (row = 0; row < size; row++) {
            u16 value = readWord(src) & (0xffff >> ((2 - rowBytes) * 8));
            u32 a = colour * expand(value);
            u32 b = colour * expand(value >> 8);
            u32 *row;
            u32 middle;

            b = (b | ((b << 8) | (b << 4))) | (a >> 28) | (a >> 24);
            a = a | ((a << 8) | (a << 4));
            row = &dst[tilesPerRow * (y >> 3) + (x >> 3)].rows[y & 7];
            y++;
            row[0] = (row[0] & mask(a << shift)) | (a << shift);
            middle = (a >> (32 - shift)) | (b << shift);
            row[8] = (row[8] & mask(middle)) | middle;
            row[16] = (row[16] & mask(b >> (32 - shift))) | (b >> (32 - shift));
            src += rowBytes;
        }
    } else {
        for (row = 0; row < size; row++) {
            u16 value = readWord(src) & (0xffff >> ((2 - rowBytes) * 8));
            u32 a = colour * expand(value);
            u32 b = colour * expand(value >> 8);
            u32 *row;
            u32 middle;

            b = (b | ((b << 8) | (b << 4))) | (a >> 28) | (a >> 24);
            a = a | ((a << 8) | (a << 4));
            row = &dst[tilesPerRow * (y >> 3) + (x >> 3)].rows[y & 7];
            y++;
            row[0] = (row[0] & mask(a << shift)) | (a << shift);
            middle = (a >> (32 - shift)) | (b << shift);
            row[8] = (row[8] & mask(middle)) | middle;
            src += rowBytes;
        }
    }
}
