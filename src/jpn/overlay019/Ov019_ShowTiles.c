#include "../game/ov019_core.h"

/* Points a rectangle of the map to tiles that follow each other. */
void Ov019_ShowTiles(u16 *map, u16 tile, int width, int height, int palette) {
    int y;
    int x;

    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            map[x] = tile | MAP_PALETTE(palette);
            tile++;
        }
        map += MAP_COLUMNS;
    }
}
