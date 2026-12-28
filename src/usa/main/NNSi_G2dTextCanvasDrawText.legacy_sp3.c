#include "game/text_canvas.h"

extern void NNSi_G2dFontGetTextRect(G2dTextSize *out, G2dFont *a, int b, int spacing, const char *str);
extern void NNSi_G2dTextCanvasDrawTextAlign(G2dTextCanvas *canvas, int left, int a2, int width,
        int colour,
    int flags, const char *text);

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
