#include "../game/font_drawing.h"
#include "game/text_canvas.h"

void NNSi_G2dTextCanvasDrawTextRect(G2dTextCanvas *canvas, int x, int y, int width, int height,
    int colour,
    int flags, const void *text) {
    if (flags & 0x100) {
        y += height - NNSi_G2dFontGetTextHeight(canvas->font, canvas->vSpace, text);
    } else if (flags & 0x80) {
        int t = NNSi_G2dFontGetTextHeight(canvas->font, canvas->vSpace, text);

        y += (height + 1) / 2 - (t + 1) / 2;
    }
    NNSi_G2dTextCanvasDrawTextAlign(canvas, x, y, width, colour, flags, text);
}
