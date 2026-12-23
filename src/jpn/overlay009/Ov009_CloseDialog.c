#include "../game/ov009_core.h"

/* Turns the two layers of the dialog off. */
int Ov009_CloseDialog(Dialog *dialog) {
    u32 planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;

    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~(PLANE_BG0 | PLANE_BG1));
    REG_DB_BG0OFS = 0;
    REG_DB_BG1OFS = 0;
    return 1;
}
