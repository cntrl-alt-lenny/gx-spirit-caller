#include "game/hw_registers.h"
#include "game/script_objects.h"

/* Enable BG0 for an active visible camera. Otherwise keep BG0 and hide the other planes. */
int Script_UpdateCameraPlanes(ScriptCamera *camera) {
    volatile u32 *r = &REG_DISPCNT;
    u32 f;

    if (camera->active && camera->visible) {
        f = (*r & PLANES_MASK) >> 8;
        *r = (*r & ~PLANES_MASK) | PLANES(f | PLANE_BG0);
    } else {
        f = (*r & PLANES_MASK) >> 8;
        *r = (*r & ~PLANES_MASK) | PLANES(f & PLANE_BG0);
    }
    return 1;
}
