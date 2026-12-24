#include "../game/ov011_core.h"

/* Loads the hit map of the view: a background whose colours say which area, or which spot of an
 * area, a point belongs to. */
void Ov011_LoadHitMap(void) {
    MapWork *map = &gOv011_Map;
    char *path;

    if (data_ov011_021d3f20.work.hitMapFile != 0) {
        Task_InvokeLocked(map->hitMapFile);
    }
    switch (map->view) {
    case VIEW_ISLAND:
        path = ISLAND_HIT_MAP_PATH;
        break;
    case VIEW_AREA:
        path = gOv011_HitMapPaths[map->area];
        break;
    }
    map->hitMapFile = File_Load(path, 4, 0);
    map->hitMapTiles = GraphicsFile_GetBackgroundTiles(map->hitMapFile);
    map->hitMap = GraphicsFile_GetMap(map->hitMapFile);
    map->hitMapEntrySize = GraphicsFile_GetMapEntrySize(map->hitMapFile);
}

void Ov011_FreeHitMap(void) {
    MapWork *work = &data_ov011_021d3f20.work;
    MapWork *map = &gOv011_Map;

    if (work->hitMapFile == 0) {
        return;
    }
    Task_InvokeLocked(map->hitMapFile);
}

/* The colour at a point, in pixels: 4 bits and the palette on the island, whose map has 32 columns,
 * and 8 bits in an area, whose map has 64. The low 4 bits are the area or the spot, and in an area
 * the high ones are not 0 for a building. */
int Ov011_GetHitMapColour(int x, int y) {
    MapWork *map = &gOv011_Map;
    int tileX = x & 7;
    int row = y >> 3;
    int tileY = y & 7;
    int odd = tileX & 1;
    int entry, palette;
    u8 *tile;

    switch (data_ov011_021d3f20.work.view) {
    case VIEW_ISLAND:
        entry = *(u16 *)(map->hitMap + map->hitMapEntrySize * ((x >> 3) + (row << 5)));
        palette = entry & 0x3ff;
        palette &= 0xf000;                      /* always 0 after the line before */
        tile = map->hitMapTiles + ((entry & 0x3ff) << 5);
        return (tile[(tileY << 2) + (tileX >> 1)] >> (odd << 2)) | ((palette >> 12) << 4);
    case VIEW_AREA:
        entry = *(u16 *)(map->hitMap + map->hitMapEntrySize * ((x >> 3) + (row << 6)));
        tile = map->hitMapTiles + ((entry & 0x3ff) << 6);
        return tile[tileX + (tileY << 3)];
    default:
        return 0;
    }
}

/* The area or the spot under the pen; 0: none. */
int Ov011_GetTouchedSpot(void) {
    int x, y;

    Touch_GetPoint(&x, &y);
    x += data_ov011_021d3f20.work.scroll.x >> 12;
    y += data_ov011_021d3f20.work.scroll.y >> 12;
    return Ov011_GetHitMapColour(x, y) & 0xf;
}
