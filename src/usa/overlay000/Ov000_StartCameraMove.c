#include "../game/ov000_story.h"

/* Moves the target to a point, in 128 steps. */
void Ov000_StartCameraMove(int x, int y, int z) {
    Camera *camera = gOv000_Camera;

    Ov000_SetCameraMode(CAMERA_FROM_POSITION);
    camera->viewStart.target.x = camera->view.target.x;
    camera->viewStart.target.y = camera->view.target.y;
    camera->viewStart.target.z = camera->view.target.z;
    camera->viewDelta.target.x = x - camera->view.target.x;
    camera->viewDelta.target.y = y - camera->view.target.y;
    camera->viewDelta.target.z = z - camera->view.target.z;
    camera->timer = 256;
}
