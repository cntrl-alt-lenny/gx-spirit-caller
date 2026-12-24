#include "ov004_wifi.h"
#include <nitro/g2.h>

/* The heights in gOv004_CanvasSizes: the original names this address itself. */
extern const u16 gOv004_CanvasHeights[][2];

extern void NNS_G2dMapScrToCharText(u16 *base, int width, int height, int x, int y, int mapWidth,
                                    int firstTile, int palette);
extern void NNS_G2dCharCanvasInitForBG(TileSurface *canvas, void *tiles, int width, int height,
                                       int bpp);

static inline void SetTextLayout(TextLayout *text, TileSurface *canvas, Font *font, int letterGap,
                                  int lineGap) {
    text->canvas = canvas;
    text->font = font;
    text->letterGap = letterGap;
    text->lineGap = lineGap;
}

/* Makes the canvas of a display's BG0, empty and in palette 15. */
UiCanvas *Ov004_CreateDisplayCanvas(int display, int font) {
    UiCanvas *canvas = &gOv004_Text->canvases[display];
    int height = gOv004_CanvasHeights[display][0];
    int width = gOv004_CanvasSizes[display].width;

    canvas->chars = Ov004_AllocMemory(width * height * TILE_SIZE, 0x20);
    if (display == UI_TOP) {
        REG_DB_BG0CNT &= ~BGCNT_MOSAIC;
        REG_DB_BG0CNT = (REG_DB_BG0CNT & BGCNT_KEEP) | BG_MAP(12);
    } else {
        REG_BG0CNT &= ~BGCNT_MOSAIC;
        REG_BG0CNT = (REG_BG0CNT & BGCNT_KEEP) | BG_MAP(12);
    }
    NNS_G2dCharCanvasInitForBG(&canvas->canvas, canvas->chars, width, height, 4);
    SetTextLayout(&canvas->text, &canvas->canvas, &gOv004_Text->fonts[font], 1, 1);
    NNS_G2dMapScrToCharText(display == UI_TOP ? G2S_GetBG0ScrPtr() : G2_GetBG0ScrPtr(), width,
                            height, 0, 0, 32, gOv004_CanvasFirstTiles[display], 15);
    Ov004_ClearCanvas(canvas, 0);
    canvas->task = Ov004_AddTask(UI_TASKS_VBLANK, Ov004_SendCanvas, &gOv004_Text->dirty[display],
                                 200);
    return canvas;
}
