#include "../game/ov004_core.h"

#define TRADE_TEXT_TILE 109                 /* of the lower screen: where the line's 32 x 2 tiles start */

/* The line between the two rows of cards. */
void Ov004_ShowTradeText(int text) {
    Text_InitArea(&gTextState, 32, 2);
    Text_SetWidthModeForLanguage(gSave.language);
    MIi_CpuClearFast(0, (char *)Vram_GetSubBg1TileBase() + TRADE_TEXT_TILE * TILE_SIZE,
                     64 * TILE_SIZE);
    if (text != 0) {
        char *string = GameText_Get(text);
        char *tiles = Vram_GetSubBg1TileBase();
        int width = Text_GetWidth(string, 12);

        Text_Draw(&gTextState, string, tiles + TRADE_TEXT_TILE * TILE_SIZE, 128 - width / 2, 2,
                  12);
        Text_WriteMap(&gTextState, (u16 *)G2S_GetBG1ScrPtr() + MAP_AT(0, 10), TRADE_TEXT_TILE, 1);
    }
}
