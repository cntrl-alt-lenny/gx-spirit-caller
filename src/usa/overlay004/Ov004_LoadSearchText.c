/* USA: textWidths is at 0x0220ef44, 0x260 bytes earlier than in EUR. */
#include "../game/ov004_core.h"

/* Draws a text, centred, into the memory of sprites with 32 by 16 pixels. */
void Ov004_LoadSearchText(int index, char *text, int width) {
    int *textWidth;
    int tiles;
    int x;
    int i;
    int size = (width << 4) / 2;

    tiles = (int)Task_PostLocked(size, 4, 0);
    MIi_CpuClearFast(0, (void *)tiles, size);
    Text_InitArea(&gTextState, width / 8, 2);
    textWidth = &gOv004_Scene.textWidths[index];
    *textWidth = Text_GetWidth(text, 12);
    x = width / 2 - *textWidth / 2;
    if (x < 0) {
        x = 0;
    }
    Text_Draw(&gTextState, text, (void *)tiles, x, 1, 12);
    DC_FlushRange((void *)tiles, size);
    for (i = 0; i < width / 32; i++) {
        GXS_LoadOBJ((void *)(tiles + i * 128),
                    (index * width << 4) / 2 + SEARCH_TEXT_PICTURES + i * 256, 128);
        GXS_LoadOBJ((void *)(tiles + i * 128 + size / 2),
                    (index * width << 4) / 2 + SEARCH_TEXT_PICTURES + (i * 2 + 1) * 128, 128);
    }
    Task_InvokeLocked((void *)tiles);
}
