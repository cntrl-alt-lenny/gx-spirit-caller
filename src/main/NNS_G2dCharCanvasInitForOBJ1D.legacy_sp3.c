#include "game/display_tables.h"
#include "game/font_drawing.h"
#include "game/object_size.h"

typedef union {
    struct {
        unsigned char xShift, yShift;
    } size;
    unsigned int value;
} ObjectLayout;

/* Sets up a canvas whose characters lie in the order of one-dimensional object mapping. Its layout
 * is the size of the largest object that fits.
 * The clz instruction comes from an inline helper, because the compiler never makes it from C. */
void NNS_G2dCharCanvasInitForOBJ1D(void *canvas, int chars, int width, int height, int bpp) {
    int w = GetObjSizeIndex(width);
    int h = GetObjSizeIndex(height);
    const unsigned char *shift = gObjMaxSizeShifts[h][w];
    ObjectLayout layout;

    layout.size.xShift = shift[0];
    layout.size.yShift = shift[1];
    InitCharCanvas(canvas, (void *)chars, width, height, bpp, DrawGlyph1D, ClearContinuous,
                   ClearArea1D, layout.value);
}
