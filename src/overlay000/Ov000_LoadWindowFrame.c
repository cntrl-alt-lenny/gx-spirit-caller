/* Loads the frame of the window: a part of its picture, by the style. When it is loaded once more,
 * the layers are set up here; the first time Ov000_LoadWindowGraphics has done it. */
#include <nitro/g2.h>
#include <nitro/mi.h>

#include "game/ov000_story.h"

void Ov000_LoadWindowFrame(int first) {
    GraphicsLoadRequest load;
    StoryWindow *window = &gOv000_Story_Window;

    if (first == 0) {
        REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | (BG_MAP(1) | BG_256_COLOURS | BG_TILES(1));
        REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | (BG_MAP(3) | BG_TILES(4));
    }
    GraphicsLoad_Init(&load);
    switch (window->style) {
    case WINDOW_NAMED:
        load.left = 0;
        load.right = 32;
        load.x = 0;
        load.y = 15;
        load.top = 0;
        load.bottom = 9;
        break;
    case WINDOW_CENTRED:
        load.left = 0;
        load.right = 32;
        load.x = 0;
        load.y = 22;
        load.top = 9;
        load.bottom = 11;
        break;
    }
    load.useArea = 1;
    load.useExtendedPalette = 1;
    load.file = window->frameFile;
    load.paletteOffset = 3 * EXTENDED_PALETTE_SIZE;
    load.extendedSlot = 7;
    load.map = 0;
    load.layer = LAYER_DB_BG2;
    load.tileOffset = 0x40;
    if (first == 0) {
        MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), MAP_SIZE);
    }
    window->frameColoursWaiting = 1;
    GraphicsLoad_Run(&load);
}
