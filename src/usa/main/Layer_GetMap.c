#include "../game/graphics_file.h"

u16 *Layer_GetMap(int layer) {
    switch (layer) {
    case LAYER_BG0: return G2_GetBG0ScrPtr();
    case LAYER_BG1: return G2_GetBG1ScrPtr();
    case LAYER_BG2: return G2_GetBG2ScrPtr();
    case LAYER_BG3: return G2_GetBG3ScrPtr();
    case LAYER_OBJ: break;
    case LAYER_DB_BG0: return G2S_GetBG0ScrPtr();
    case LAYER_DB_BG1: return G2S_GetBG1ScrPtr();
    case LAYER_DB_BG2: return G2S_GetBG2ScrPtr();
    case LAYER_DB_BG3: return G2S_GetBG3ScrPtr();
    }
    return 0;
}
