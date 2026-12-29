#include "../game/font_drawing.h"
#include "game/tile_surface.h"

void NNS_G2dCharCanvasInitForBG(TileSurface *a, void *b, int c, int d, int e) {
    InitCharCanvas(a, b, c, d, e,
                  DrawGlyphLine,
                  ClearContinuous,
                  ClearAreaLine,
                  c);
}
