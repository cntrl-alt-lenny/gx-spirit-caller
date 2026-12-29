#include "../game/ov004_core.h"

#define PANEL_TEXT_PICTURES 0x400
#define PANEL_TEXT_SIZE 0x400

/* A text of 128 by 16 pixels, drawn as four sprites. */
void Ov004_LoadPanelText(int index, char *text) {
    int tiles;
    int x;
    int i;
    int offset;

    tiles = (int)Memory_AllocForGroup(PANEL_TEXT_SIZE, 4, 0);
    MIi_CpuClearFast(0, (void *)tiles, PANEL_TEXT_SIZE);
    Text_InitArea(&gTextState, 16, 2);
    x = 64 - Text_GetWidth(text, 12) / 2;
    if (x < 0) {
        x = 0;
    }
    Text_Draw(&gTextState, text, (void *)tiles, x, 1, 12);
    DC_FlushRange((void *)tiles, PANEL_TEXT_SIZE);
    offset = index * 2048 / 2 + PANEL_TEXT_PICTURES;
    for (i = 0; i < 4; i++) {
        GX_LoadOBJ((void *)(tiles + i * 128), offset, 128);
        GX_LoadOBJ((void *)(tiles + i * 128 + PANEL_TEXT_SIZE / 2),
                   index * 2048 / 2 + PANEL_TEXT_PICTURES + (i * 2 + 1) * 128, 128);
        offset += 256;
    }
    Memory_FreeBlock((void *)tiles);
}
