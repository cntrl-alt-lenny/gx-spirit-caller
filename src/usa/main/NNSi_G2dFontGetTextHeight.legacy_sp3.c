/* NNSi_G2dFontGetTextHeight: height of a string: count lines (the iterator callback
 * returns each character; 10 starts a new line) and return
 * lines * (spacing + line height) - spacing. */
#include "../game/font_drawing.h"
#include "game/text_canvas.h"

typedef struct {
    int unk00;
    int unk04;
} IteratorWords;
typedef struct {
    const char *cursor;
    IteratorWords size;
} TextIterator;

int NNSi_G2dFontGetTextHeight(G2dFont *c, int spacing, const char *str) {
    TextIterator it;
    int ch;
    IteratorWords *q;
    int lines;
    unsigned short (*next)(const char **st);

    it.cursor = str;
    q = &it.size;
    q->unk00 = 0;
    q->unk04 = 0;
    next = c->next;
    lines = 1;
    ch = next(&it.cursor);
    while (ch != 0) {
        if (ch == 10) {
            lines++;
        }
        ch = next(&it.cursor);
    }
    return lines * (spacing + c->info->lineFeed) - spacing;
}
