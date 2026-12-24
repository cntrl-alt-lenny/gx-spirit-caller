#include "../game/ov003_core.h"

/* Writes the map for a text: its tiles in order, from the given one. */
void Ov003_WriteMap(Janken *janken, u16 *map, int tile, int width, int height, int palette) {
    int row;

    for (row = 0; row < height; row++) {
        int column;

        for (column = 0; column < width; column++) {
            map[column] = tile | MAP_PALETTE(palette);
            tile = (u16)(tile + 1);
        }
        map += MAP_COLUMNS;
    }
}
