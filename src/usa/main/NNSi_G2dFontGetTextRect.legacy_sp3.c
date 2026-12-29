/* NNSi_G2dFontGetTextRect: measure a multi-line string: each NNSi_G2dFontGetStringWidth call
 * measures one line and advances str; out gets the widest line and the
 * total height ((lines - 1) * (spacing + line height) - spacing). */
#include "../game/font_drawing.h"
#include "game/text_canvas.h"


void NNSi_G2dFontGetTextRect(G2dTextSize *out, G2dFont *font, int hSpace, int vSpace,
        const char *str) {
    G2dTextSize res = {0, 0};
    int lines = 1;

    while (str != 0) {
        int w = NNSi_G2dFontGetStringWidth(font, hSpace, str, &str);
        if (w > res.w) {
            res.w = w;
        }
        lines++;
    }
    res.h = (lines - 1) * (vSpace + font->info->lineFeed) - vSpace;
    *out = res;
}
