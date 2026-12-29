#include "../game/font_drawing.h"
#include "ov004_wifi.h"

void Ov004_DrawTextInBox(UiCanvas *canvas, int x, int y, int width, int height, int color,
                         int flags, const u16 *text) {
    NNSi_G2dTextCanvasDrawTextRect(&canvas->text, x, y, width, height, color, flags, text);
}
