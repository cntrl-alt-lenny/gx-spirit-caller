#include "../game/ov004_core.h"

/* "Yes" and "No". */
void Ov004_ShowTradeButtons(int isShown) {
    int i;

    Text_SetWidthModeForLanguage(gSave.language);
    Text_InitArea(&gTextState, 10, 3);
    for (i = 0; i < 2; i++) {
        int firstTile = 241 + i * 30;
        int column = i * 11;
        char *tiles = Vram_GetSubBg1TileBase();

        MIi_CpuClearFast(0, tiles + firstTile * TILE_SIZE, 30 * TILE_SIZE);
        if (isShown) {
            char *text = GameText_Get(i + TEXT_YES);
            int isFirst;

            tiles = Vram_GetSubBg1TileBase();
            isFirst = i == 0 ? 1 : 0;
            Text_Draw(&gTextState, text, tiles + firstTile * TILE_SIZE,
                          isFirst * 3 + (40 - Text_GetWidth(text, 12) / 2), 6, 12);
            Text_WriteMap(&gTextState, (u16 *)G2S_GetBG1ScrPtr() + MAP_AT(5, 17) + column,
                          firstTile, 1);
        }
    }
}
