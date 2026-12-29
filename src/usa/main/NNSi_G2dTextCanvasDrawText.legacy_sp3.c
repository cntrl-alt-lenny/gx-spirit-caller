#include "../game/font_drawing.h"
#include "game/text_canvas.h"

void NNSi_G2dTextCanvasDrawText(G2dTextCanvas *canvas, int x, int y, int colour, int flags,
    const void *text) {
    G2dTextSize sz;

    NNSi_G2dFontGetTextRect(&sz, canvas->font, canvas->hSpace, canvas->vSpace, text);
    if (flags & 0x10) {
        x -= (sz.w + 1) / 2;
    } else if (flags & 0x20) {
        x -= sz.w;
    }
    if (flags & 2) {
        y -= (sz.h + 1) / 2;
    } else if (flags & 4) {
        y -= sz.h;
    }
    NNSi_G2dTextCanvasDrawTextAlign(canvas, x, y, sz.w, colour, flags, text);
}
