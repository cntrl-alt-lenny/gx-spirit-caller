#include "../game/script_layers.h"
#include "../game/script_objects.h"

int Script_UpdateWindowPlanes(ScriptEffect *effect) {
    u32 mask;

    switch (effect->window) {
    case 0:
        mask = 1;
        goto updateMainWindow;
    case 1:
        mask = 2;
    updateMainWindow:
        if (effect->active && effect->visible) {
            u32 layers = (REG_DISPCNT & 0xe000) >> 13;

            REG_DISPCNT = (REG_DISPCNT & ~0xe000) | ((mask |
                layers) << 13);
        } else {
            u32 layers = (REG_DISPCNT & 0xe000) >> 13;

            REG_DISPCNT = (REG_DISPCNT & ~0xe000) | ((~mask &
                layers) << 13);
        }
        break;
    case 2:
        mask = 1;
        goto updateSubWindow;
    case 3:
        mask = 2;
    updateSubWindow:
        if (effect->active && effect->visible) {
            u32 layers = (REG_DB_DISPCNT & 0xe000) >> 13;

            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0xe000) | ((mask |
                layers) << 13);
        } else {
            u32 layers = (REG_DB_DISPCNT & 0xe000) >> 13;

            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0xe000) | ((~mask &
                layers) << 13);
        }
        break;
    }
    return 1;
}
