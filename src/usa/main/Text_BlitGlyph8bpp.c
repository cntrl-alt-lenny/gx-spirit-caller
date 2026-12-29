#include "../game/glyph_tiles.h"
typedef unsigned int u32;

static inline u32 readword(u32 src) {
    u32 shift = (src & 3) * 8;
    const u32 *p = (const u32 *)(src & ~3);

    return (p[0] >> shift) | (p[1] << (32 - shift));
}

static inline u32 spread(u32 v) {
    return ((v & 0x00f000f0) << 4) | (v & 0x000f000f);
}

static inline u32 mask(u32 x) {
    x |= (x & 0x07070707) + 0x07070707;
    x = (x & 0x08080808) >> 3;
    return (x + 0x7f7f7f7f) ^ 0x80808080;
}

static inline void put(u32 *out, u32 v, u32 palette) {
    u32 a = palette | spread(((v & 0xff00) << 8) | (v & 0xff));
    u32 b = palette | spread(((v & 0xff0000) >> 16) | ((v & 0xff000000) >> 8));
    u32 maskA = mask(a);
    u32 maskB;

    out[0] = (out[0] & maskA) | (a & ~maskA);
    maskB = mask(b);
    out[1] = (out[1] & maskB) | (b & ~maskB);
}

/* Expand four-bit pixels into bytes, with the palette in the high nibble. */
void Text_BlitGlyph8bpp(u32 src, int x, int y, int size, u32 paletteIndex,
        int tilesPerRow, GlyphTile8 *dst,
    int rowBytes) {
    int row;
    int shift = (x & 7) * 4;
    u32 palette = paletteIndex * 0x10101010;

    for (row = 0; row < size; row++) {
        u32 a = readword(src);
        u32 b = readword(src + 4) & (0xffffffffU >> (32 - (size - 8) * 4));
        u32 *out = &dst[tilesPerRow * (y >> 3) + (x >> 3)].rows[(y & 7) * 2];

        y++;
        put(out, a << shift, palette);
        put(out + 16, (a >> (32 - shift)) | (b << shift), palette);
        put(out + 32, b >> (32 - shift), palette);
        src += rowBytes;
    }
}
