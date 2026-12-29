#include "../game/script_views.h"
#include <nitro/mi.h>

#include "../game/script_objects.h"

/* Clears the camera except for the state of its script. */
int Script_ResetCamera(ScriptCamera *camera) {
    ScriptObjectState saved = camera->state;
    int i;
    u8 *motionFlags;

    Fill32(0, camera, sizeof(ScriptCamera));
    camera->state = saved;
    camera->active = 1;
    camera->visible = 1;
    Script_UpdateCameraPlanes(camera);
    Script_SetCameraLayerPriority(camera);
    Script_SetClearColour(camera);
    motionFlags = &camera->motions[0].flags;
    for (i = 0; i < SCRIPT_CAMERA_MOTIONS; i++, motionFlags += sizeof(ScriptMotion)) {
        camera->motions[i].slot = -1;
        *motionFlags &= ~1;                 /* active */
    }
    return 1;
}
