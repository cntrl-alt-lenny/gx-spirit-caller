#include "../game/library_objects.h"

extern int NNSi_G2dFontGetStringWidth(G2dFont *font, int hSpace, const char *str,
    const char **end);
extern void NNSi_G2dTextCanvasDrawString(G2dTextCanvas *canvas, int x, int y, int colour,
    const char *text, const char **end);

/* Draws text line by line. flags set each line to the right or centre of [left, left + width],
 * else it starts at left. A line wider than width is not cut. */
void NNSi_G2dTextCanvasDrawTextAlign(G2dTextCanvas *canvas, int left, int y, int width,
    int colour, int flags, const char *text) {
    char lineFeed = canvas->font->info->lineFeed;
    int lineHeight = canvas->vSpace + lineFeed;
    const char *line = text;

    if (line == 0) {
        return;
    }
    do {
        int x = left;

        if (flags & G2D_HORIZONTAL_RIGHT) {
            int lineWidth = NNSi_G2dFontGetStringWidth(canvas->font, canvas->hSpace, line, 0);

            x = left + (width - lineWidth);
        } else if (flags & G2D_HORIZONTAL_CENTER) {
            int half = (width + 1) / 2;
            int lineWidth = NNSi_G2dFontGetStringWidth(canvas->font, canvas->hSpace, line, 0);

            x = left + (half - (lineWidth + 1) / 2);
        }
        NNSi_G2dTextCanvasDrawString(canvas, x, y, colour, line, &line);
        y += lineHeight;
    } while (line != 0);
}
