#include "ov004_wifi.h"

extern int NNSi_G2dCalcRequiredOBJ(u32 x, u32 y);
extern void NNS_G2dCharCanvasInitForOBJ1D(void *canvas, int chars, int width, int height, int bpp);

/* Where the tiles that were given out are; numbers count in steps of four tiles. */
static inline int GetTileAddress(int display, int tile) {
    int base = display == UI_TOP ? 0x6600000 : 0x6400000;

    return base + (tile << 7);
}

/* Makes a canvas for text on a sprite; width and height are in tiles. Also returns how many
 * hardware entries such a sprite needs. */
UiCanvas *Ov004_CreateSpriteCanvas(int display, int width, int height, int fromStart,
                                   int *entryCount, int font) {
    UiCanvas *canvas;
    int tile;
    Font *fontWork;

    canvas = Ov004_TakeFromPool(gOv004_Text->pool);
    canvas->width = width;
    canvas->height = height;
    canvas->chars = Ov004_AllocTiles(display, width * height, fromStart, &tile);
    canvas->tile = tile;
    *entryCount = NNSi_G2dCalcRequiredOBJ(width, height);
    NNS_G2dCharCanvasInitForOBJ1D(canvas, GetTileAddress(display, tile), width, height, 4);
    canvas->canvas.fill(&canvas->canvas, 0);
    fontWork = &gOv004_Text->fonts[font];
    canvas->text.canvas = &canvas->canvas;
    canvas->text.font = fontWork;
    canvas->text.letterGap = 1;
    canvas->text.lineGap = 1;
    return canvas;
}
