#include "../game/ov015_core.h"

u16 *Ov015_GetLayerMap(int layer) {
    switch (layer) {
    case MAIN_BG0:
        return G2_GetBG0ScrPtr();
    case MAIN_BG1:
        return G2_GetBG1ScrPtr();
    case MAIN_BG2:
        return G2_GetBG2ScrPtr();
    case MAIN_BG3:
        return G2_GetBG3ScrPtr();
    case SUB_BG0:
        return G2S_GetBG0ScrPtr();
    case SUB_BG1:
        return G2S_GetBG1ScrPtr();
    case SUB_BG2:
        return G2S_GetBG2ScrPtr();
    case SUB_BG3:
        return G2S_GetBG3ScrPtr();
    default:
        return 0;
    }
}
