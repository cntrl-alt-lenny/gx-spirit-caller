#include "ov004_wifi.h"

extern void NNSi_G2dTextCanvasDrawTextRect(G2dTextCanvas *canvas, int x, int y, int width, int height,
                                           int colour, int flags, const void *text);

void Ov004_DrawTextInBox(UiCanvas *canvas, int x, int y, int width, int height, int color,
                         int flags, const u16 *text) {
    NNSi_G2dTextCanvasDrawTextRect(&canvas->text, x, y, width, height, color, flags, text);
}
