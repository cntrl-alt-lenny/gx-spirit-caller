#include "../game/font_drawing.h"
#include "game/tile_surface.h"

void InitCharCanvas(TileSurface *dst, void *pixels, int width, int height, int bpp,
        CanvasDraw draw, CanvasFill clear, CanvasClearArea clearArea, int layout) {
    dst->width = width;
    dst->height = height;
    dst->bpp = (unsigned char)bpp;
    dst->pixels = pixels;
    dst->draw = draw;
    dst->fill = clear;
    dst->clearArea = clearArea;
    dst->layout = layout;
}
