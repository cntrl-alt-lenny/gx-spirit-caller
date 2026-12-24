#include "../game/ov000_story.h"

/* A free camera had no angles, so they are worked out first. */
void Ov000_SetCameraMode(int mode) {
    Camera *camera = gOv000_Camera;

    if (camera->mode == CAMERA_FREE) {
        Ov000_FindCameraAngles();
    }
    camera->mode = (short)mode;
    if (mode == CAMERA_BY_CALLBACK) {
        camera->timer = 0xffff;
    }
}
