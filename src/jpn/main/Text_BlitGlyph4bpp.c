#include "../game/glyph_tiles.h"
typedef unsigned int u32;

static inline u32 blend(u32 pixels, u32 bg) {
    u32 mask = pixels | ((pixels & 0x77777777) + 0x77777777);

    mask = ((mask & 0x88888888) >> 3) + 0x77777777;
    return pixels | (bg & (mask ^ 0x88888888));
}

static inline u32 readWord(u32 src) {
    u32 shift = ((u32)src & 3) * 8;
    const u32 *p = (const u32 *)((u32)src & ~3);
    u32 high = p[1];
    u32 low = p[0];

    return (low >> shift) | (high << (32 - shift));
}

/* Merge the glyph into four-bit tiles, preserving the background under transparent pixels. */
void Text_BlitGlyph4bpp(u32 src, int x, int y, int size, int tilesPerRow,
        GlyphTile4 *dst, u32 rowBytes) {
    int row;
    int offset = x & 7;
    int shift = offset * 4;

    if (size + offset > 16) {
        for (row = 0; row < size; row++) {
            u32 a = readWord(src);
            u32 b = readWord(src + 4) & (0xffffffffu >> (32 - (size - 8) * 4));
            GlyphTile4 *tile = &dst[tilesPerRow * (y >> 3) + (x >> 3)];
            u32 *p = &tile->rows[y & 7];
            u32 middle;

            *p = blend(a << shift, *p);
            middle = (a >> (32 - shift)) | (b << shift);
            p[8] = blend(middle, p[8]);
            p[16] = blend(b >> (32 - shift), p[16]);
            src += rowBytes;
            y++;
        }
    } else {
        for (row = 0; row < size; row++) {
            u32 a = readWord(src);
            u32 b = readWord(src + 4) & (0xffffffffu >> (32 - (size - 8) * 4));
            u32 middle;
            GlyphTile4 *tile = &dst[tilesPerRow * (y >> 3) + (x >> 3)];
            u32 *p = &tile->rows[y & 7];

            *p = blend(a << shift, *p);
            middle = (a >> (32 - shift)) | (b << shift);
            p[8] = blend(middle, p[8]);
            src += rowBytes;
            y++;
        }
    }
}
