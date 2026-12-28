/* NNSi_G2dFontGetTextRect: measure a multi-line string: each NNSi_G2dFontGetStringWidth call
 * measures one line and advances str; out gets the widest line and the
 * total height ((lines - 1) * (spacing + line height) - spacing). */
#include "game/text_canvas.h"

extern int NNSi_G2dFontGetStringWidth(G2dFont *c, int spacing, const char *str, const char **end);

void NNSi_G2dFontGetTextRect(G2dTextSize *out, G2dFont *c, int a1, int spacing, const char *str) {
    G2dTextSize res = {0, 0};
    int lines = 1;

    while (str != 0) {
        int w = NNSi_G2dFontGetStringWidth(c, a1, str, &str);
        if (w > res.w) {
            res.w = w;
        }
        lines++;
    }
    res.h = (lines - 1) * (spacing + c->info->lineFeed) - spacing;
    *out = res;
}
