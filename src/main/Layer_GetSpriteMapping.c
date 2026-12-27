#include "game/graphics_file.h"

extern int data_02191e30[2];

int Layer_GetSpriteMapping(int layer) {
    switch (layer) {
    case LAYER_OBJ: return data_02191e30[0];
    case LAYER_DB_OBJ: return data_02191e30[1];
    }
    return 0;
}
