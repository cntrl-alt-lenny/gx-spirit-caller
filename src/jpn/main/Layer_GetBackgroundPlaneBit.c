#include "../game/graphics_file.h"

int Layer_GetBackgroundPlaneBit(int layer) {
    switch (layer) {
    case LAYER_BG0: return PLANE_BG0;
    case LAYER_BG1: return PLANE_BG1;
    case LAYER_BG2: return PLANE_BG2;
    case LAYER_BG3: return PLANE_BG3;
    case LAYER_DB_BG0: return PLANE_BG0;
    case LAYER_DB_BG1: return PLANE_BG1;
    case LAYER_DB_BG2: return PLANE_BG2;
    case LAYER_DB_BG3: return PLANE_BG3;
    default: return 0;
    }
}
