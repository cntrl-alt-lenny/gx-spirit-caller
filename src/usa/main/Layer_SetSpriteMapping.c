#include "../game/graphics_file.h"

extern int data_02191d50[2];

void Layer_SetSpriteMapping(int layer, int mapping) {
    /* Keep the main store last to preserve the branch order. */
    if (layer == LAYER_OBJ) {
        goto mainEngine;
    }
    if (layer == LAYER_DB_OBJ) {
        data_02191d50[1] = mapping;
    }
    return;
mainEngine:
    data_02191d50[0] = mapping;
}
