#include "../game/ov004_core.h"

/* The line between the two rows of cards. */
void Ov004_ShowTradeText(int text) {
    Text_InitArea(&gTextState, 32, 2);
    Text_SetLanguage(gSave.language);
    MIi_CpuClearFast(0, (char *)Vram_GetBankBaseE() + 109 * TILE_SIZE, 64 * TILE_SIZE);
    if (text != 0) {
        char *string = GameText_Get(text);
        char *tiles = Vram_GetBankBaseE();
        int width = Text_GetWidth(string, 12);

        Text_Draw(&gTextState, string, tiles + 109 * TILE_SIZE, 128 - width / 2, 2, 12);
        Text_WriteMap(&gTextState, (u16 *)G2S_GetBG1ScrPtr() + MAP_AT(0, 10), 109, 1);
    }
}
