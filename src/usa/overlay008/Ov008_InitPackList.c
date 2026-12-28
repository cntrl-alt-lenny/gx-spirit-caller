#include "../game/ov008_core.h"

/* Defined here, because the original loads its address twice below. mwccarm does that only in the
 * file that defines it. */
PackList gOv008_PackList = {0};

/* The list from the start, with the frame of the page and the window that makes sold-out packs
 * darker. */
int Ov008_InitPackList(void) {
    u32 planes;

    MIi_CpuClearFast(0, &gOv008_PackList, sizeof(PackList));
    planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
    planes &= ~PLANE_BG1;
    planes |= PLANE_BG3;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, PLANE_OBJ, -8);
    REG_DB_WINOUT = (REG_DB_WINOUT & ~WINOUT_OBJ_MASK) | 0x3000;
    REG_DB_WINOUT = (REG_DB_WINOUT & ~WINOUT_OUTSIDE_MASK) | 0x1f;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~WINDOWS_MASK) | WINDOW_OBJ;
    gOv008_PackList.selected = NO_PACK;
    return 1;
}
