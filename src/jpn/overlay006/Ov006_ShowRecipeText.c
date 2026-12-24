#include "../game/ov006_core.h"

int Ov006_ShowRecipeText(RecipePage *page, int show) {
    if (show) {
        u32 planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
        u32 rest = REG_DB_DISPCNT & ~PLANES_MASK;

        REG_DB_DISPCNT = rest | PLANES(planes | PLANE_BG3);
    } else {
        u32 planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
        u32 rest = REG_DB_DISPCNT & ~PLANES_MASK;

        REG_DB_DISPCNT = rest | PLANES(planes & ~PLANE_BG3);
    }
    return 1;
}
