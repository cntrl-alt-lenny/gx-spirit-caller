#include "../game/ov006_core.h"

int Ov006_ShowDialogWindow(Dialog *dialog, int show) {
    if (show) {
        u32 planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
        u32 rest = REG_DB_DISPCNT & ~PLANES_MASK;

        REG_DB_DISPCNT = rest | PLANES(planes | PLANE_BG1);
    } else {
        u32 planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
        u32 rest = REG_DB_DISPCNT & ~PLANES_MASK;

        REG_DB_DISPCNT = rest | PLANES(planes & ~PLANE_BG1);
    }
    return 1;
}
