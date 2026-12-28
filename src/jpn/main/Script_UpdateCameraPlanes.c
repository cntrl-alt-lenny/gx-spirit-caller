#include "../game/script_objects.h"

/* Shows or hides BG0, the layer of the 3D picture. */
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
