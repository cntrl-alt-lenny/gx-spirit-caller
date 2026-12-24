#include "../game/ov000_story.h"

/* Ends a move. The target follows from the angles. */
void Ov000_SetCameraPosition(int x, int y, int z) {
    Camera *camera = gOv000_Camera;

    camera->view.position.x = x;
    camera->view.position.y = y;
    camera->view.position.z = z;
    camera->timer = 0;
    Ov000_SetCameraMode(CAMERA_FROM_POSITION);
    Ov000_ApplyCameraAngles(camera);
}
