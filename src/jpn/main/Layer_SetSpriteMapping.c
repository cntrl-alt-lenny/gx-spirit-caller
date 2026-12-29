#include "../game/graphics_file.h"

extern int gLayerSpriteMappings[2];

void Layer_SetSpriteMapping(int layer, int mapping) {
    if (layer != LAYER_OBJ) {
        if (layer == LAYER_DB_OBJ) {
            gLayerSpriteMappings[1] = mapping;
        }
        return;
    }
    gLayerSpriteMappings[0] = mapping;
}
