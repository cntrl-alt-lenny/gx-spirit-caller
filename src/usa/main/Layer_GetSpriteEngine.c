#include "../game/graphics_file.h"

int Layer_GetSpriteEngine(int layer) {
    switch (layer) {
    case LAYER_OBJ: return ENGINE_MAIN;
    case LAYER_DB_OBJ: return ENGINE_SUB;
    }
    return ENGINE_MAIN | ENGINE_SUB;
}
