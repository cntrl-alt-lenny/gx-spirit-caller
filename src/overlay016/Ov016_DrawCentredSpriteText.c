#include "game/ov016_core.h"

/* Like Ov016_DrawSpriteText, with the text in the middle; the arithmetic is needed here too. */
void Ov016_DrawCentredSpriteText(int tile, char *buffer, char *text, int size) {
    int width = size / 8;           /* pixels */
    char *tiles;
    char *secondRow;
    int i;

    MIi_CpuClearFast(0, buffer, size);
    func_02001d0c(&data_02102c90, width / 8, 2);
    func_02004f58(&data_02102c90, text, buffer, (width - func_020054a4(text, 12)) / 2, 2, 12);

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
