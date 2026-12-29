#include "../game/card_text.h"
#include "../game/graphics_file.h"

void *Layer_GetTiles(int layer) {
    switch (layer) {
    case LAYER_BG0: return G2_GetBG0CharPtr();
    case LAYER_BG1: return G2_GetBG1CharPtr();
    case LAYER_BG2: return G2_GetBG2CharPtr();
    case LAYER_BG3: return G2_GetBG3CharPtr();
    case LAYER_OBJ: return (void *)OBJ_TILES;
    case LAYER_DB_BG0: return Vram_GetSubBg0TileBase();
    case LAYER_DB_BG1: return Vram_GetSubBg1TileBase();
    case LAYER_DB_BG2: return G2S_GetBG2CharPtr();
    case LAYER_DB_BG3: return G2S_GetBG3CharPtr();
    case LAYER_DB_OBJ: return (void *)SUB_OBJ_TILES;
    }
    return 0;
}
