#include "../game/ov021_core.h"

/* Shows or hides the names, which are on BG3 of the sub engine. */
int Ov021_ShowStaffRoll(StaffRoll *roll, int shown) {
    roll->shown = shown;
    {
        volatile u32 *display = &REG_DB_DISPCNT;

        if (shown) {
            u32 planes = (*display & PLANES_MASK) >> 8;
            u32 rest = *display & ~PLANES_MASK;

            *display = rest | PLANES(planes | PLANE_BG3);
        } else {
            u32 planes = (*display & PLANES_MASK) >> 8;
            u32 rest = *display & ~PLANES_MASK;

            *display = rest | PLANES(planes & ~PLANE_BG3);
        }
        return 1;
    }
}
