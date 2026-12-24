#include "game/ov019_core.h"

#define TITLE_TILE 0x9a
#define TITLE_COLUMNS 22

/* Draws the title and the labels of the upper screen, and the first duelist. */
int Ov019_InitInfo(DuelistInfo *info) {
    u16 colours[16];
    u16 *map;

    MIi_CpuCopyFast(gTextPalette, BG_PALETTE(0), PALETTE_SIZE);
    Palette_MakeGradient(colours, 0x3ff, 0);
    MIi_CpuCopyFast(colours, BG_PALETTE(1), PALETTE_SIZE);
    Palette_MakeGradient(colours, 0, 0x7fff);
    MIi_CpuCopyFast(colours, BG_PALETTE(2), PALETTE_SIZE);

    map = G2_GetBG0ScrPtr();
    Text_InitArea(&gTextState, TITLE_COLUMNS, 2);
    MIi_CpuClearFast(0, G2_GetBG0CharPtr() + TITLE_TILE * TILE_SIZE, TITLE_COLUMNS * 2 * TILE_SIZE);
    Text_DrawWithOutline(&gTextState, GameText_Get(TEXT_DUELIST_INFO),
        G2_GetBG0CharPtr() + TITLE_TILE * TILE_SIZE,
        168 - Text_GetWidth(GameText_Get(TEXT_DUELIST_INFO), 12), 1, 12);
    Ov019_ShowTiles(map + MAP_AT(10, 0), TITLE_TILE, TITLE_COLUMNS, 2, 2);

    if (info->duelist > 0) {
        u16 *nameMap = G2_GetBG1ScrPtr();

        Text_InitArea(&gTextState, 6, 2);
        MIi_CpuClearFast(0, G2_GetBG1CharPtr() + 2 * TILE_SIZE, 6 * 2 * TILE_SIZE);
        Text_DrawWithOutline(&gTextState, GameText_Get(TEXT_NAME),
            G2_GetBG1CharPtr() + 2 * TILE_SIZE, 2, 3, 10);
        Ov019_ShowTiles(nameMap + MAP_AT(15, 3), 2, 6, 2, 1);
        {
            u16 *deckMap = G2_GetBG1ScrPtr() + MAP_AT(15, 8);

            Text_InitArea(&gTextState, 6, 2);
            MIi_CpuClearFast(0, G2_GetBG1CharPtr() + 14 * TILE_SIZE, 6 * 2 * TILE_SIZE);
            Text_DrawWithOutline(&gTextState, GameText_Get(TEXT_DECK),
                G2_GetBG1CharPtr() + 14 * TILE_SIZE, 2, 3, 10);
            Ov019_ShowTiles(deckMap, 14, 6, 2, 1);
        }
        {
            u16 *map;
            int x = 2;

            map = G2_GetBG1ScrPtr();
            Text_InitArea(&gTextState, 6, 3);
            MIi_CpuClearFast(0, G2_GetBG1CharPtr() + 26 * TILE_SIZE, 6 * 3 * TILE_SIZE);
            if (gSave.language == LANGUAGE_JAPANESE) {
                x += 8;
            }
            Text_DrawWithOutline(&gTextState, GameText_Get(TEXT_STRENGTH),
                G2_GetBG1CharPtr() + 26 * TILE_SIZE, x, 10, 10);
            Ov019_ShowTiles(map + MAP_AT(14, 13), 26, 6, 3, 1);

            /* The texts of Ov019_DrawInfo. */
            map = G2_GetBG1ScrPtr() + MAP_AT(13, 1);
            Ov019_ShowTiles(map + MAP_AT(0, 4), INFO_NAME_TILE, INFO_COLUMNS, 2, 0);
            map = G2_GetBG1ScrPtr() + MAP_AT(13, 2);
            Ov019_ShowTiles(map + MAP_AT(0, 8), INFO_DECK_TILE, INFO_COLUMNS, 2, 0);
            map = G2_GetBG1ScrPtr() + MAP_AT(21, 1);
            Ov019_ShowTiles(map + MAP_AT(0, 12), INFO_STARS_TILE, INFO_STARS_COLUMNS, 3, 0);
        }
        Ov019_DrawInfo(info);
        Ov019_LoadPortraits(info);
        {
            u32 planes = (REG_DISPCNT & PLANES_MASK) >> 8;

            REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK)
                | PLANES(planes | PLANE_BG0 | PLANE_BG1 | PLANE_OBJ);
        }
        VBlank_SetCallback(Ov019_SendPortraitPalettes);
    }
    return 1;
}
