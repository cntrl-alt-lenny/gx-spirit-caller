#include "../game/ov015_core.h"

void Ov015_ClearTiles(int layer, int first, int count) {
    Fill32(0, (char *)Ov015_GetLayerTiles(layer) + first * TILE_SIZE, count * TILE_SIZE);
}
