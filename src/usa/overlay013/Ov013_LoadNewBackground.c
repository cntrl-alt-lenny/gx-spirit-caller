#include "../game/ov013_core.h"

/* Loads a new background for BG0 of the lower screen, if one is waiting. Nothing in this overlay
 * asks for it. */
void Ov013_LoadNewBackground(void) {
    GraphicsLoadRequest load;
    AcademyWork *work = &gOv013_Work;

    if (gOv013_Scene.work.newBackground != 0) {
        GraphicsLoad_Init(&load);
        load.file = work->newBackground;
        load.map = 0;
        load.tileOffset = 0;
        load.paletteOffset = EXTENDED_PALETTE_SIZE;
        load.layer = LAYER_BG0;
        load.useExtendedPalette = 1;
        load.x = 0;
        load.y = 0;
        load.extendedSlot = 2;
        if (work->unk150 == 1) {
            load.layer = LAYER_BG0;
            load.height = 64;
            load.left = 0;
            load.right = 64;
            load.width = 64;
            load.top = 0;
            load.bottom = 64;
            load.useArea = 1;
            load.useExtendedPalette = 0;
            load.paletteOffset = 0;
        }
        GraphicsLoad_Run(&load);
        Task_Invoke(load.file);
        work->newBackground = 0;
        Ov000_ShowPlanes(0, PLANE_BG0);
        GX_SetGraphicsMode(1, 0, 0);
    }
}
