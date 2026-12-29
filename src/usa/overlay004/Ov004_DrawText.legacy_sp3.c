#include "../game/font_drawing.h"
#include "ov004_wifi.h"

void Ov004_DrawText(UiCanvas *canvas, int x, int y, int color, int flags, const u16 *text) {
    NNSi_G2dTextCanvasDrawText(&canvas->text, x, y, color, flags, text);
}
