/* In the vertical blank: sends the colours that have changed, the visible part of the time bar, and
 * the label of the menu. */
#include <nitro/g2.h>
#include <nitro/gx_load.h>
#include <nitro/mi.h>

#include "game/ov000_story.h"

void Ov000_SendGraphics(void) {
    Background *background = &gOv000_Story_Background;
    StoryWindow *window = &gOv000_Story_Window;
    GraphicsLoadRequest load;

    if (gOv000_Story.background.frontLoaded && background->frontColoursWaiting) {
        Vram_BeginSubBgPaletteLoad();
        /* 0x4000: slot 2, which BG0 uses here. */
        GXS_LoadBGExtPltt(gOv000_ShiftedColours, 0x4000, EXTENDED_PALETTE_SIZE);
        Vram_EndSubBgPaletteLoad();
        background->frontColoursWaiting = 0;
    }
    if (background->backColoursWaiting && background->backFile) {
        GraphicsLoad_Init(&load);
        load.file = background->backFile;
        load.layer = LAYER_DB_BG1;
        load.x = 0;
        load.y = 0;
        load.map = -1;
        load.tileOffset = -1;
        load.paletteOffset = EXTENDED_PALETTE_SIZE;
        load.useExtendedPalette = 1;
        load.extendedSlot = 3;
        GraphicsLoad_Run(&load);
        background->backColoursWaiting = 0;
    }
    if (window->barFile && window->barHeight != window->lastBarHeight) {
        GraphicsLoadRequest bar;
        int height = window->barHeight;
        GraphicsLoad_Init(&bar);
        bar.file = window->barFile;
        bar.layer = LAYER_DB_BG2;
        bar.left = 0;
        bar.right = 32;
        bar.x = 0;
        bar.y = 0;
        bar.top = 4 - height;
        bar.bottom = 4;
        bar.useArea = 1;
        bar.map = 0;
        bar.tileOffset = 0x2040;
        bar.paletteOffset = 4 * EXTENDED_PALETTE_SIZE;
        bar.useExtendedPalette = 1;
        bar.extendedSlot = window->barColoursWaiting ? 2 : -1;
        bar.keepTiles = 1;
        MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), 0x100);
        GraphicsLoad_Run(&bar);
        window->lastBarHeight = window->barHeight;
        window->barColoursWaiting = 0;
    }
    if (window->frameColoursWaiting) {
        window->frameColoursWaiting = 0;
        GraphicsLoad_Init(&load);
        load.file = window->frameFile;
        load.useExtendedPalette = 1;
        load.paletteOffset = 3 * EXTENDED_PALETTE_SIZE;
        load.extendedSlot = 2;
        load.map = -1;
        load.layer = LAYER_DB_BG2;
        load.tileOffset = -1;
        GraphicsLoad_Run(&load);
    }
    if (window->labelStale) {
        Ov000_DrawChosenLabel(window->choice);
        window->labelStale = 0;
    }
}
