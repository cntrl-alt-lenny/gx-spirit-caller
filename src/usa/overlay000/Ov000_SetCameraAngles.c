#include "../game/ov000_core.h"

/* The modes that start from the position count the first two angles the other way round. */
void Ov000_SetCameraAngles(int x, int y, int z) {
    Camera *camera = gOv000_Camera;

    switch (camera->mode) {
    case CAMERA_FROM_POSITION:
    case CAMERA_FROM_POSITION_2:
    case CAMERA_BY_CALLBACK:
        camera->angleX = -x;
        camera->angleY = -y;
        camera->angleZ = z;
        return;
    }
    camera->angleX = x;
    camera->angleY = y;
    camera->angleZ = z;
}
