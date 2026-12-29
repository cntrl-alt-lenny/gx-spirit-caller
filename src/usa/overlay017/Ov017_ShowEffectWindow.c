#include "../game/ov017_core.h"

/* Shows the window for the effect of a spirit: the frame on BG2 and the text on BG1. Both maps are
 * 512 pixels wide and scrolled by 160 now, so the window is in two parts: 12 columns in the first
 * half of the map, 20 in the second one. */
void Ov017_ShowEffectWindow(ChoiceList *list) {
    GraphicsLoadRequest load;
    u16 *map;
    u16 tile;
    int row;
    int column;

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv017_PathEffectWindow, 4, 0);
    load.layer = LAYER_BG2;
    load.tileOffset = 0x40;
    load.keepTiles = 1;
    load.useExtendedPalette = 1;
    load.paletteOffset = 2 * EXTENDED_PALETTE_SIZE;
    load.useArea = 1;
    load.extendedSlot = 7;
    load.x = 0;
    load.y = 15;
    load.left = 20;
    load.top = 0;
    load.right = 32;
    load.bottom = 9;
    GraphicsLoad_Run(&load);
    load.map = (int)G2_GetBG2ScrPtr() + MAP_SIZE;
    load.x = 12;
    load.y = 15;
    load.left = 0;
    load.top = 0;
    load.right = 20;
    load.bottom = 9;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    map = G2_GetBG1ScrPtr() + MAP_AT(0, 18);
    tile = EFFECT_TILE + 18;
    for (row = 0; row < EFFECT_ROWS; row++) {
        for (column = 0; column < EFFECT_COLUMNS - 18; column++) {
            map[column] = (tile + column) | MAP_PALETTE(3);
        }
        map += MAP_COLUMNS;
        tile += EFFECT_COLUMNS;
    }
    {
        int row;
        int column;

        map = G2_GetBG1ScrPtr() + MAP_SIZE / 2 + MAP_AT(14, 18);
        tile = EFFECT_TILE;
        for (row = 0; row < EFFECT_ROWS; row++) {
            for (column = 0; column < 18; column++) {
                map[column] = (tile + column) | MAP_PALETTE(3);
            }
            map += MAP_COLUMNS;
            tile += EFFECT_COLUMNS;
        }
    }
    Ov017_DrawSpiritEffect(list);
}
