#include "../game/ov005_local.h"

/* All 32 rows of the map: the picture is as high as the map and repeats. Tile 0 stays empty. */
void Ov005_WriteTreeListMap(TreeList *list) {
    u16 *map = (u16 *)list->map + (list->window.left >> 3);
    int x, y;
    int tile = 1;

    for (y = 0; y < 32; y++) {
        for (x = 0; x < list->width; x++) {
            *map = MAP_PALETTE(list->palette) | tile++;
            map++;
        }
        map += MAP_COLUMNS - list->width;
    }
}
