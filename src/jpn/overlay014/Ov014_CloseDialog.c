#include "../game/ov014_core.h"

/* Hides the layers of the dialog. */
int Ov014_CloseDialog(YesNoDialog *dialog) {
    u32 planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;

    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~(PLANE_BG0 | PLANE_BG1));
    REG_DB_BG0OFS = 0;
    REG_DB_BG1OFS = 0;
    return 1;
}
