#include "../game/graphics_file.h"

extern int gLayerSpriteMappings[2];

int Layer_GetSpriteMapping(int layer) {
    switch (layer) {
    case LAYER_OBJ: return gLayerSpriteMappings[0];
    case LAYER_DB_OBJ: return gLayerSpriteMappings[1];
    }
    return 0;
}
