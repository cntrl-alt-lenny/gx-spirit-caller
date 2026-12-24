#include "../game/ov000_story.h"

/* At once: the move that this starts is ended again. */
void Ov000_SetCameraTarget(int x, int y, int z) {
    Camera *camera = gOv000_Camera;

    camera->view.target.x = x;
    camera->view.target.y = y;
    camera->view.target.z = z;
    Ov000_StartCameraMove(x, y, z);
    camera->timer = 0;
    camera->distance = VEC_Distance(&camera->view.target, &camera->view.position);
    Ov000_FindCameraAngles();
    Ov000_SetCameraMode(CAMERA_FROM_POSITION);
    Ov000_ApplyCameraAngles(camera);
}
