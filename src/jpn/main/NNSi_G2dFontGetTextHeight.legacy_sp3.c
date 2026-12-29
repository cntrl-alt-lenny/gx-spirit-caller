/* NNSi_G2dFontGetTextHeight: height of a string: count lines (the iterator callback
 * returns each character; 10 starts a new line) and return
 * lines * (spacing + line height) - spacing. */
#include "../game/font_drawing.h"
#include "game/text_canvas.h"

typedef struct {
    int a;
    int b;
} Pair;
typedef struct {
    const char *p;
    Pair size;
} Iter;

int NNSi_G2dFontGetTextHeight(G2dFont *c, int spacing, const char *str) {
    Iter it;
    int ch;
    Pair *q;
    int lines;
    unsigned short (*next)(const char **st);

    it.p = str;
    q = &it.size;
    q->a = 0;
    q->b = 0;
    next = c->next;
    lines = 1;
    ch = next(&it.p);
    while (ch != 0) {
        if (ch == 10) {
            lines++;
        }
        ch = next(&it.p);
    }
    return lines * (spacing + c->info->lineFeed) - spacing;
}
