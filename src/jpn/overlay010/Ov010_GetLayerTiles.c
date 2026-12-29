#include "../game/ov010_core.h"

void *Ov010_GetLayerTiles(int layer) {
    switch (layer) {
    case MAIN_BG0:
        return G2_GetBG0CharPtr();
    case MAIN_BG1:
        return G2_GetBG1CharPtr();
    case MAIN_BG2:
        return G2_GetBG2CharPtr();
    case MAIN_BG3:
        return G2_GetBG3CharPtr();
    case SUB_BG0:
        return Vram_GetSubBg0TileBase();
    case SUB_BG1:
        return Vram_GetSubBg1TileBase();
    case SUB_BG2:
        return G2S_GetBG2CharPtr();
    case SUB_BG3:
        return G2S_GetBG3CharPtr();
    default:
        return 0;
    }
}
