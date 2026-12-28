#include "../game/graphics_file.h"

extern int gLayerSpriteMappings[2];

void Layer_SetSpriteMapping(int layer, int mapping) {
    /* Keep the main store last to preserve the branch order. */
    if (layer == LAYER_OBJ) {
        goto mainEngine;
    }
    if (layer == LAYER_DB_OBJ) {
        gLayerSpriteMappings[1] = mapping;
    }
    return;
mainEngine:
    gLayerSpriteMappings[0] = mapping;
}
