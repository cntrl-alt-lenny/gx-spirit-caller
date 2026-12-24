#include "../game/ov016_core.h"

/* Draws a text into the tiles of a row of sprites of 32 x 16 pixels. The text functions write two
 * long rows of tiles; a sprite wants its own two rows one after the other. `tile` counts in steps
 * of 128 bytes.
 *
 * The numbers multiplied and divided again are bits of 4-bit pixels; shorter forms do not match. */
void Ov016_DrawSpriteText(int tile, char *buffer, char *text, int size) {
    int width = size / 8;           /* pixels */
    char *tiles;
    char *secondRow;
    int i;

    MIi_CpuClearFast(0, buffer, size);
    func_02001cec(&data_02102bb0, width / 8, 2);
    func_02004f3c(&data_02102bb0, text, buffer, 2, 2, 12);

    tiles = (char *)(SUB_OBJ_TILES + (tile << 7));
    MIi_CpuClearFast(0, tiles, (width * 16) / 2);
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
