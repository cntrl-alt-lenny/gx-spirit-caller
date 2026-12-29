#include "../game/font_drawing.h"
#include "game/text_canvas.h"
typedef unsigned short u16;
typedef unsigned int u32;
#include "game/font_ranges.h"

extern u16 GetGlyphIndex(G2dGlyphRange *r, u32 key);

u16 NNS_G2dFontFindGlyphIndex(G2dFont *o, u32 key) {
    G2dGlyphRange *r = o->info->glyphs;
    while (r != 0) {
        if (r->lo <= key && key <= r->hi) {
            return GetGlyphIndex(r, key);
        }
        r = r->next;
    }
    return 0xffff;
}
