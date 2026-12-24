#include "../game/ov000_story.h"

/* The angles from position and target. */
void Ov000_FindCameraAngles(void) {
    int x;
    Camera *camera = gOv000_Camera;
    int dx = camera->view.target.x - camera->view.position.x;
    int dz = camera->view.target.z - camera->view.position.z;
    int length = FX_Sqrt(FX_MUL(dx, dx) + FX_MUL(dz, dz));

    x = camera->view.position.x - camera->view.target.x;
    camera->angleX = RADIANS_TO_ANGLE(
        FX_Atan2(camera->view.position.y - camera->view.target.y, length));
    camera->angleY = RADIANS_TO_ANGLE(
        FX_Atan2(x, camera->view.position.z - camera->view.target.z));
    camera->angleZ = 0;
}
