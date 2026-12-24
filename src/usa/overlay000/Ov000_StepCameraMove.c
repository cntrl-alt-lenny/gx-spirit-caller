#include "../game/ov000_story.h"

/* The way done, 0 to FX(2), by a cosine: slow at both ends. */
#define WAY(t) (COSINE(((t) + 256) << 7) + FX(1))
#define MOVED(member) \
    camera->viewStart.member + ((camera->viewDelta.member * WAY(t)) >> 13)

/* One step of a move, or the callback in its place. */
void Ov000_StepCameraMove(void) {
    int t;
    Camera *camera = gOv000_Camera;
    short x, y, z;

    if (camera->timer == 0) {
        return;
    }
    switch (camera->mode) {
    case CAMERA_BY_CALLBACK:
    case CAMERA_FREE:
        if (camera->callback) {
            camera->callback(&camera->timer);
        }
        return;
    }
    t = 256 - camera->timer;
    switch (camera->mode) {
    case CAMERA_FROM_POSITION:
    case CAMERA_FROM_POSITION_2:
    case CAMERA_BY_CALLBACK:
        x = (u16)-camera->angleX;
        y = (u16)-camera->angleY;
        z = camera->angleZ;
        break;
    default:
        x = camera->angleX;
        y = camera->angleY;
        z = camera->angleZ;
    }
    if (camera->angleXDelta) {
        x = camera->angleXStart + ((camera->angleXDelta * WAY(t)) >> 13);
    }
    if (camera->angleYDelta) {
        y = camera->angleYStart + ((camera->angleYDelta * WAY(t)) >> 13);
    }
    if (camera->angleZDelta) {
        z = camera->angleZStart + ((camera->angleZDelta * WAY(t)) >> 13);
    }
    Ov000_SetCameraAngles(x, y, z);
    if (camera->distanceDelta) {
        camera->distance =
            (short)(camera->distanceStart + ((camera->distanceDelta * WAY(t)) >> 13));
    }
    if (camera->viewDelta.position.x) {
        camera->view.position.x = MOVED(position.x);
    }
    if (camera->viewDelta.position.y) {
        camera->view.position.y = MOVED(position.y);
    }
    if (camera->viewDelta.position.z) {
        camera->view.position.z = MOVED(position.z);
    }
    if (camera->viewDelta.target.x) {
        camera->view.target.x = MOVED(target.x);
    }
    if (camera->viewDelta.target.y) {
        camera->view.target.y = MOVED(target.y);
    }
    if (camera->viewDelta.target.z) {
        camera->view.target.z = MOVED(target.z);
    }
    camera->timer -= 2;
}
