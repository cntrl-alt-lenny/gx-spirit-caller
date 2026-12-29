#include "../game/vram_banks.h"
#include "ov004_wifi.h"

/* Task: sends the tiles of a display's canvas to the screen if they were changed. */
void Ov004_SendCanvas(UiTask *task, void *arg) {
    u8 *dirty = arg;
    int size;

    if (*dirty == 0) {
        return;
    }
    if (dirty == &gOv004_Text->dirty[0]) {
        size = (gOv004_CanvasSizes[0].width * gOv004_CanvasSizes[0].height) * TILE_SIZE;
        DC_FlushRange(gOv004_Text->canvases[0].chars, size);
        Vram_LoadBg0Tiles(gOv004_Text->canvases[0].chars, gOv004_CanvasFirstTiles[0] * TILE_SIZE, size);
    } else {
        size = (gOv004_CanvasSizes[1].width * gOv004_CanvasSizes[1].height) * TILE_SIZE;
        DC_FlushRange(gOv004_Text->canvases[1].chars, size);
        Vram_LoadSubBg0Tiles(gOv004_Text->canvases[1].chars, gOv004_CanvasFirstTiles[1] * TILE_SIZE, size);
    }
    *dirty = 0;
}
