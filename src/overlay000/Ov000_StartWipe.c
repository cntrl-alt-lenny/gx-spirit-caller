/* Starts a wipe: a black picture that covers the upper screen, or uncovers it again. It takes the
 * layer of the window, which has to be loaded again after it. */
#include "game/ov000_story.h"

void Ov000_StartWipe(int pattern, int uncovers) {
    GraphicsLoadRequest load;
    WipeFiles files = gOv000_WipeFiles;

    gOv000_Story.window.loaded = 0;
    gOv000_Story.background.wipeUncovers = uncovers;
    gOv000_Story.background.wipePattern = pattern;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | (BG_MAP(4) | BG_TILES(2));
    Ov000_RemoveBlendPlanes(SCREEN_SUB, PLANE_BG2, 0);
    GraphicsLoad_Init(&load);
    load.file = File_Load(files.paths[gOv000_Story.background.wipePattern], 4, 0);
    load.layer = LAYER_DB_BG2;
    load.x = 0;
    load.y = 0;
    load.map = -1;
    load.tileOffset = 0;
    load.paletteOffset = 6 * PALETTE_SIZE;      /* WIPE_PALETTE in Ov000_UpdateBackground.c */
    load.useExtendedPalette = 0;
    GraphicsLoad_Run(&load);
    Ov000_ShowPlanes(SCREEN_SUB, PLANE_BG2);
    gOv000_Story.background.wipeTime = 255;
    REG_DB_BG2OFS = 0;
}
