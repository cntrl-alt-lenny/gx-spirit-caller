#include "../game/ov004_core.h"

#define TRADE_TEXT_PICTURES 0x80
#define TRADE_TEXT_SIZE 0x600

/* A text of 192 by 16 pixels, drawn as six sprites. */
void Ov004_LoadTradeText(int index, char *text) {
    int tiles;
    int x;
    int i;
    int offset;

    tiles = (int)Memory_AllocForGroup(TRADE_TEXT_SIZE, 4, 0);
    MIi_CpuClearFast(0, (void *)tiles, TRADE_TEXT_SIZE);
    Text_InitArea(&gTextState, 24, 2);
    x = 96 - Text_GetWidth(text, 12) / 2;
    if (x <= 0) {
        x = 0;
    }
    Text_Draw(&gTextState, text, (void *)tiles, x, 1, 12);
    DC_FlushRange((void *)tiles, TRADE_TEXT_SIZE);
    offset = index * 3 * 1024 / 2 + TRADE_TEXT_PICTURES;
    for (i = 0; i < 6; i++) {
        GXS_LoadOBJ((void *)(tiles + i * 128), offset, 128);
        GXS_LoadOBJ((void *)(tiles + i * 128 + TRADE_TEXT_SIZE / 2),
                    index * 3 * 1024 / 2 + TRADE_TEXT_PICTURES + (i * 2 + 1) * 128, 128);
        offset += 256;
    }
    Memory_FreeBlock((void *)tiles);
}
