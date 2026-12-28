#include "../game/ov016_core.h"

/* Like Ov016_DrawSpriteText, with the text in the middle. size: bytes of the buffer used for this
 * text. The comment there explains the numbers that are multiplied and divided again. */
void Ov016_DrawCentredSpriteText(int tile, char *buffer, char *text, int size) {
    int width = size / 8;           /* pixels */
    char *tiles;
    char *secondRow;
    int i;

    MIi_CpuClearFast(0, buffer, size);
    Text_InitArea(&gTextState, width / 8, 2);
    Text_Draw(&gTextState, text, buffer, (width - Text_GetWidth(text, 12)) / 2, 2, 12);

    tiles = (char *)(SUB_OBJ_TILES + (tile << 7));
    MIi_CpuClearFast(0, tiles, 0x400);
    i = 0;
    if ((width / 32) * 2 <= 0) {
        return;
    }
    secondRow = buffer + (width * 8) / 2;
    do {
        MIi_CpuCopyFast(buffer + ((i / 2) * 256) / 2, tiles + (i * 256) / 2, 4 * TILE_SIZE);
        MIi_CpuCopyFast(secondRow + ((i / 2) * 256) / 2, tiles + ((i + 1) * 256) / 2,
            4 * TILE_SIZE);
        i += 2;
    } while (i < (width / 32) * 2);
}
