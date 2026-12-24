#include "../game/ov016_core.h"

/* Hides the layers of the dialog. */
int Ov016_CloseDialog(Dialog *dialog) {
    int planes, rest;

    dialog->visible = 0;
    planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
    rest = planes & ~(PLANE_BG0 | PLANE_BG1);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(rest);
    REG_DB_BG0OFS = 0;
    REG_DB_BG1OFS = 0;
    return 1;
}
