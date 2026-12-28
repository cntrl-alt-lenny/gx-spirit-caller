#include "game/text_canvas.h"
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct G2dWidthRange {
    u16 lo;
    u16 hi;
    struct G2dWidthRange *next;
    u32 data[1];
} Node;

signed char *NNS_G2dFontGetCharWidthsFromIndex(G2dFont *o, u32 key) {
    Node *n;
    G2dFontInfo *t = o->info;

    n = t->widths;
    while (n != 0) {
        if (n->lo <= key && key <= n->hi) {
            return (signed char *)n->data + (key - n->lo) * o->unitSize;
        }
        n = n->next;
    }
    return (signed char *)t + 4;
}
