#include "game/tile_surface.h"

extern void InitCharCanvas(TileSurface *dst, void *pixels, int width, int height, int bpp,
        CanvasDraw draw, CanvasFill clear, CanvasClearArea clearArea, int layout);
extern void DrawGlyphLine(TileSurface *img, G2dFont *font, int x, int y, int n, Glyph *src);
extern void ClearContinuous(TileSurface *img, unsigned int v);
extern void ClearAreaLine(TileSurface *s, unsigned int color, int x, int y, int w, int h);

void NNS_G2dCharCanvasInitForBG(TileSurface *a, void *b, int c, int d, int e) {
    InitCharCanvas(a, b, c, d, e,
                  DrawGlyphLine,
                  ClearContinuous,
                  ClearAreaLine,
                  c);
}
