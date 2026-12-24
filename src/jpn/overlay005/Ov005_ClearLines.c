#include "../game/ov005_local.h"

/* Clears lines of pixels in the picture of the list. One line of a tile has 4 bytes: first the rest
 * of a row of tiles, then whole rows, then the start of one more. */
void Ov005_ClearLines(TreeList *list, int page, int y, int count) {
    int start = (y >> 3) * TILE_SIZE * list->width;
    char *dest;
    int i;
    u32 size;
    int line = y & 7;

    dest = (char *)list->tiles[page] + (start + line * 4);
    if (line) {
        /* A for loop does not match, nor does int for size. */
        i = 0;
        if (i < list->width) {
            size = (8 - line) * 4;
            do {
                Fill32(0, dest, size);
                i++;
                dest += TILE_SIZE;
            } while (i < list->width);
        }
        count -= 8 - line;
    }
    i = count / 8;
    if (i > 0) {
        dest -= line * 4;
        Fill32(0, dest, list->width * (i * TILE_SIZE));
        count -= i * 8;
        dest += list->width * (i * TILE_SIZE);
    }
    if (count > 0) {
        for (i = 0; i < list->width; i++) {
            Fill32(0, dest, count * 4);
            dest += TILE_SIZE;
        }
    }
}
