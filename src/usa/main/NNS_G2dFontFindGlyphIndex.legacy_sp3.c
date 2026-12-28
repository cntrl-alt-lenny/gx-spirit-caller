#include "game/text_canvas.h"
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct G2dGlyphRange {
    u16 lo;
    u16 hi;
    u32 pad;
    struct G2dGlyphRange *next;
} Rng;

extern u16 GetGlyphIndex(Rng *r, u32 key);

u16 NNS_G2dFontFindGlyphIndex(G2dFont *o, u32 key) {
    Rng *r = o->info->glyphs;
    while (r != 0) {
        if (r->lo <= key && key <= r->hi) {
            return GetGlyphIndex(r, key);
        }
        r = r->next;
    }
    return 0xffff;
}
