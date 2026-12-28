#include "ov004_wifi.h"

extern int NNS_G2dCharCanvasDrawChar(TileSurface *canvas, G2dFont *font, int x, int y, int color,
                                     u16 key);

void Ov004_DrawCharacter(TileSurface *canvas, int x, int y, int color, u16 character, int font) {
    NNS_G2dCharCanvasDrawChar(canvas, &gOv004_Text->fonts[font], x, y, color, character);
}
