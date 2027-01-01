#include "game/text.h"
#include "game/glyph_tiles.h"
#include "game/display_tables.h"

static inline u32 readword(u32 src) {
    u32 shift = (src & 3) * 8;
    const u32 *p = (const u32 *)(src & ~3);

    return (p[0] >> shift) | (p[1] << (32 - shift));
}

static inline u32 expand(u8 v) {
    u8 high = (v & 0xf0) >> 4;
    u8 low = v & 0xf;

    return gTextNibblePixels[high] | (gTextNibblePixels[low] << 16);
}

/* 0xf in every pixel of x that is 0, 0 in the others: what to keep of the tile. */
static inline u32 mask(u32 x) {
    x |= (x & 0x77777777) + 0x77777777;
    x = (x & 0x88888888) >> 3;
    return (x + 0x77777777) ^ 0x88888888;
}

/* Expand each font bit to a four-bit pixel in the selected colour. */
void Text_BlitOwnGlyph(u32 src, int x, int y, int size, int tilesPerRow, GlyphTile4 *dst,
                       int rowBytes) {
    int row;
    u32 colour = gTextSettings.drawingShadow ? gTextSettings.shadow : gTextSettings.colour;
    int offset = x & 7;
    int shift = offset * 4;

    if (size + offset > 16) {
        for (row = 0; row < size; row++) {
            u16 v = readword(src) & (0xffff >> ((2 - rowBytes) * 8));
            u32 a = expand(v) * colour;
            u32 b = expand(v >> 8) * colour;
            u32 *out = &dst[tilesPerRow * (y >> 3) + (x >> 3)].rows[y & 7];

            y++;
            u32 left = a << shift;
            u32 leftMask = mask(left);

            out[0] = left | (out[0] & leftMask);
            u32 middle = (a >> (32 - shift)) | (b << shift);
            u32 middleMask = mask(middle);

            out[8] = middle | (out[8] & middleMask);
            u32 right = b >> (32 - shift);
            u32 rightMask = mask(right);

            out[16] = right | (out[16] & rightMask);
            src += rowBytes;
        }
    } else {
        for (row = 0; row < size; row++) {
            u16 v = readword(src) & (0xffff >> ((2 - rowBytes) * 8));
            u32 a = expand(v) * colour;
            u32 b = expand(v >> 8) * colour;
            u32 *out = &dst[tilesPerRow * (y >> 3) + (x >> 3)].rows[y & 7];

            y++;
            u32 left = a << shift;
            u32 leftMask = mask(left);

            out[0] = left | (out[0] & leftMask);
            u32 middle = (a >> (32 - shift)) | (b << shift);
            u32 middleMask = mask(middle);

            out[8] = middle | (out[8] & middleMask);
            src += rowBytes;
        }
    }
}
