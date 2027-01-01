#include "../game/font_drawing.h"
#include "game/text_canvas.h"
typedef unsigned short u16;
typedef unsigned int u32;
#include "game/font_ranges.h"

signed char *NNS_G2dFontGetCharWidthsFromIndex(G2dFont *o, u32 key) {
    G2dWidthRange *n;
    G2dFontInfo *t = o->info;

    n = t->widths;
    while (n != 0) {
        if (n->lo <= key && key <= n->hi) {
            return n->data + (key - n->lo) * o->unitSize;
        }
        n = n->next;
    }
    return t->widthsWithoutRange;
}
