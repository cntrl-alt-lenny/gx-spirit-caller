#include "../game/ov011_core.h"

/* Loads the buildings of an area in place of the last ones. */
void Ov011_LoadPlaceSprites(int area) {
    MapWork *map = &gOv011_Map;

    if (data_ov011_021d3f20.work.placeLoaded[0] != 0) {
        SpriteSet_Free(map->placeAnimations, map->placeSprites, map->placeLoaded);
    }
    func_0201e78c();
    SpriteSet_Load(&map->placeAnimations, &map->placeCells, map->placeSprites, 0x6800, 0xe0,
        ENGINE_MAIN, &gOv011_PlaceFiles[area - 1], 0, 4 * PALETTE_SIZE, map->placeLoaded);
}
