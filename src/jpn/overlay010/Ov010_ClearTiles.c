#include "../game/ov010_core.h"

void Ov010_ClearTiles(int layer, int first, int count) {
    Fill32(0, (char *)Ov010_GetLayerTiles(layer) + first * TILE_SIZE, count * TILE_SIZE);
}
