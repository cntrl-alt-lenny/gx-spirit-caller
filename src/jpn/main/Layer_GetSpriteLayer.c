#include "../game/graphics_file.h"

int Layer_GetSpriteLayer(int engine) {
    switch (engine) {
    case ENGINE_MAIN: return LAYER_OBJ;
    case ENGINE_SUB: return LAYER_DB_OBJ;
    }
    return 0;
}
