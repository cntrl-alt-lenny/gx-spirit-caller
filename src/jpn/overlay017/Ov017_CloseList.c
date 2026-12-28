#include "../game/ov017_core.h"

/* Hides the background of the list. */
int Ov017_CloseList(ChoiceList *unused0) {
    u32 planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;

    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~PLANE_BG2);
    MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), MAP_SIZE);
    return 1;
}
