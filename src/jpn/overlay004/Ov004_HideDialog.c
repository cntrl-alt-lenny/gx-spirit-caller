#include "../game/ov004_core.h"

int Ov004_HideDialog(Dialog *dialog) {
    volatile u32 *dispcnt = &REG_DB_DISPCNT;
    u32 planes = (*dispcnt & PLANES_MASK) >> 8;
    u32 rest = *dispcnt & ~PLANES_MASK;

    *dispcnt = rest | PLANES(planes & ~(PLANE_BG0 | PLANE_BG1));
    REG_DB_BG0OFS = 0;
    REG_DB_BG1OFS = 0;
    return 1;
}
