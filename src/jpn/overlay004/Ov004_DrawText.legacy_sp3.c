#include "ov004_wifi.h"

extern void NNSi_G2dTextCanvasDrawText(G2dTextCanvas *canvas, int x, int y, int colour, int flags,
                                       const void *text);

void Ov004_DrawText(UiCanvas *canvas, int x, int y, int color, int flags, const u16 *text) {
    NNSi_G2dTextCanvasDrawText(&canvas->text, x, y, color, flags, text);
}
