#include "../game/script_tables.h"
#include "../game/graphics_file.h"

void Layer_SetSpriteMapping(int layer, int mapping) {
    if (layer != LAYER_OBJ) {
        if (layer == LAYER_DB_OBJ) {
            gLayerSpriteMappings[1] = mapping;
        }
        return;
    }
    gLayerSpriteMappings[0] = mapping;
}
