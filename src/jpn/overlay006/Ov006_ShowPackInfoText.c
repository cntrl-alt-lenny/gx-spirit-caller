#include "../game/ov006_core.h"

int Ov006_ShowPackInfoText(PackInfo *info, int show) {
    if (show) {
        u32 planes = (REG_DISPCNT & PLANES_MASK) >> 8;
        u32 rest = REG_DISPCNT & ~PLANES_MASK;

        REG_DISPCNT = rest | PLANES(planes | (PLANE_BG2 | PLANE_BG3));
    } else {
        u32 planes = (REG_DISPCNT & PLANES_MASK) >> 8;
        u32 rest = REG_DISPCNT & ~PLANES_MASK;

        REG_DISPCNT = rest | PLANES(planes & ~(PLANE_BG2 | PLANE_BG3));
    }
    return 1;
}
