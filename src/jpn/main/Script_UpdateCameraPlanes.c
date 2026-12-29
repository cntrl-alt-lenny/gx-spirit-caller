#include "../game/script_objects.h"

/* Enable BG0 for an active visible camera. Otherwise keep BG0 and hide the other planes. */
int Script_UpdateCameraPlanes(ScriptCamera *camera) {
    volatile u32 *r = (volatile u32 *)0x4000000;
    u32 f;

    if (camera->active && camera->visible) {
        f = (*r & 0x1f00) >> 8;
        *r = (*r & ~0x1f00) | ((f | 1) << 8);
    } else {
        f = (*r & 0x1f00) >> 8;
        *r = (*r & ~0x1f00) | ((f & 1) << 8);
    }
    return 1;
}
