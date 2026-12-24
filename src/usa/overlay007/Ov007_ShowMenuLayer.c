#include "../game/ov007_core.h"

int Ov007_ShowMenuLayer(EffectMenu *menu, int isShown) {
    volatile u32 *display = &REG_DB_DISPCNT;

    if (isShown) {
        u32 planes = (*display & PLANES_MASK) >> 8;

        *display = (*display & ~PLANES_MASK) | PLANES(planes | PLANE_BG3);
    } else {
        u32 planes = (*display & PLANES_MASK) >> 8;

        *display = (*display & ~PLANES_MASK) | PLANES(planes & ~PLANE_BG3);
    }
    return 1;
}
