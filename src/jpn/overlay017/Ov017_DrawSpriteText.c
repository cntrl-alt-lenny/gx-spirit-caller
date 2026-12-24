#include "../game/ov017_core.h"

/* Draws a text into the tiles of a row of sprites of 32 x 16 pixels. The text functions write two
 * long rows of tiles; a sprite wants its own two rows one after the other. `tile` counts in steps
 * of 128 bytes; `flags` is one of TEXT_LEFT, TEXT_CENTRE and TEXT_RIGHT. */
void Ov017_DrawSpriteText(int tile, char *buffer, char *text, int size, int flags) {
    int width = size / 8;           /* pixels */
    int align = flags & 3;
    int fontSize = flags >> 2;
    char *tiles;
    int i;

    if (fontSize == 0) {
        fontSize = 12;
    }
    MIi_CpuClearFast(0, buffer, size);
    Text_InitArea(&gTextState, width / 8, 2);
    switch (align) {
    case TEXT_LEFT:
        Text_DrawWithOutline(&gTextState, text, buffer, 2, 2, fontSize);
        break;
    case TEXT_CENTRE:
        Text_DrawWithOutline(&gTextState, text, buffer, (width - Text_GetWidth(text, fontSize)) / 2, 1,
            fontSize);
        break;
    case TEXT_RIGHT:
        Text_DrawWithOutline(&gTextState, text, buffer, width - Text_GetWidth(text, fontSize) - 2, 2,
            fontSize);
        break;
    }
    tiles = (char *)(SUB_OBJ_TILES + (tile << 7));
    MIi_CpuClearFast(0, tiles, size);
    i = 0;
    if ((width / 32) * 2 <= 0) {
        return;
    }
    do {
        MIi_CpuCopyFast(buffer + ((i / 2) * 256) / 2, tiles + (i * 256) / 2, 4 * TILE_SIZE);
        MIi_CpuCopyFast(buffer + (width * 8) / 2 + ((i / 2) * 256) / 2,
            tiles + ((i + 1) * 256) / 2, 4 * TILE_SIZE);
        i += 2;
    } while (i < (width / 32) * 2);
}
