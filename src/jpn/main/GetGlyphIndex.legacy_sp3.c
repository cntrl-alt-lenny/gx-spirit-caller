typedef unsigned short u16;
typedef unsigned int u32;
typedef struct GlyphMapEntry {
    u16 key;
    u16 glyph;
} GlyphMapEntry;

#include "game/font_ranges.h"

u16 GetGlyphIndex(G2dGlyphRange *r, u32 key) {
    u16 glyph = 0xffff;

    switch (r->kind) {
    case 0:
        glyph = r->data[0] + (key - r->lo);
        break;
    case 1:
        glyph = r->data[key - r->lo];
        break;
    case 2: {
        u16 *data = r->data;
        GlyphMapEntry *lo = (GlyphMapEntry *)(data + 1);
        GlyphMapEntry *hi = lo + (data[0] - 1);
        while (lo <= hi) {
            GlyphMapEntry *mid = lo + (hi - lo) / 2;

            if (mid->key < key) {
                lo = mid + 1;
            } else if (key < mid->key) {
                hi = mid - 1;
            } else {
                glyph = mid->glyph;
                break;
            }
        }
        break;
    }
    }
    return glyph;
}
