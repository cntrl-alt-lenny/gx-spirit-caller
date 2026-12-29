#include "../game/script_layers.h"
#include "../game/script_objects.h"

int Script_UpdateBackgroundPlanes(ScriptBackground *background) {
    u32 mask;

    switch (background->layer) {
    case 0:
        mask = PLANE_BG0;
        goto updateMainLayers;
    case 1:
        mask = PLANE_BG1;
        goto updateMainLayers;
    case 2:
        mask = PLANE_BG2;
        goto updateMainLayers;
    case 3:
        mask = PLANE_BG3;
    updateMainLayers:
        if (background->active && background->visible) {
            u32 layers = (REG_DISPCNT & PLANES_MASK) >> 8;

            REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(mask | layers);
        } else {
            u32 layers = (REG_DISPCNT & PLANES_MASK) >> 8;

            REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(~mask & layers);
        }
        break;
    case 4:
        mask = PLANE_BG0;
        goto updateSubLayers;
    case 5:
        mask = PLANE_BG1;
        goto updateSubLayers;
    case 6:
        mask = PLANE_BG2;
        goto updateSubLayers;
    case 7:
        mask = PLANE_BG3;
    updateSubLayers:
        if (background->active && background->visible) {
            u32 layers = (REG_DB_DISPCNT & PLANES_MASK) >> 8;

            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(mask | layers);
        } else {
            u32 layers = (REG_DB_DISPCNT & PLANES_MASK) >> 8;

            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(~mask & layers);
        }
        break;
    }
    return 1;
}
