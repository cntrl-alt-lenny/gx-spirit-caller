typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Pair {
    u16 key;
    u16 glyph;
} Pair;

typedef struct G2dGlyphRange {
    u16 lo, hi;
    u16 kind, pad;
    struct G2dGlyphRange *next;
    u16 data[1];
} Rng;

u16 GetGlyphIndex(Rng *r, u32 key) {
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
        Pair *lo = (Pair *)(data + 1);
        Pair *hi = lo + (data[0] - 1);
        while (lo <= hi) {
            Pair *mid = lo + (hi - lo) / 2;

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
