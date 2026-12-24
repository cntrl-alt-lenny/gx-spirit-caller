#include "../game/ov015_core.h"

void Ov015_WriteMap(int layer, const TileArea *area, int tile, int palette) {
    u16 *map = Ov015_GetLayerMap(layer);
    int width, height;
    int x, y;

    map += MAP_AT(area->x, area->y);
    height = area->height;
    width = area->width;
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            *map = tile | MAP_PALETTE(palette);
            map++;
            tile++;
        }
        map += MAP_COLUMNS - width;
    }
}
