#include "game/ov008_core.h"

#define PERCENT_TILE 0xd1
#define PERCENT_COLUMNS 32
#define PERCENT_ROWS 2

/* Writes how many of the cards of the pack the player has ("80% collected"), at the bottom right of
 * the upper screen. */
void Ov008_DrawPercent(void) {
    char text[64];
    char *tiles;
    int x;

    /* The original adds the last 0x1000 later. */
    tiles = (char *)G2_GetBG2CharPtr() + (PERCENT_TILE * TILE_SIZE - 0x1000);
    MIi_CpuClearFast(0, tiles + 0x1000, (PERCENT_COLUMNS * PERCENT_ROWS + 4) * TILE_SIZE);
    OS_SPrintf(text, func_0202c0c0(TEXT_PERCENT_COLLECTED), gOv008_InfoPointer->percent);
    if (gOv008_InfoPointer->percent >= 100) {
        strcat(text, data_02104f4c.language == LANGUAGE_JAPANESE
            ? gOv008_CompleteSignJapanese : gOv008_CompleteSign);
    }
    x = 248 - func_020054a4(text, 12);
    if (x < 0) {
        x = 0;
    }
    func_02001d0c(&data_02102c90, PERCENT_COLUMNS, PERCENT_ROWS);
    func_02005088(&data_02102c90, text, tiles + 0x1000, x, 2, 12);
    func_02001e94(&data_02102c90, G2_GetBG2ScrPtr() + MAP_AT(0, 22), PERCENT_TILE, 1);
}
