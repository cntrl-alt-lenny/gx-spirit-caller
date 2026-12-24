#include "../game/ov000_story.h"

/* Finds the position from the target or the target from the position, and the upward direction. The
 * mode is that of the given camera, but the angles are those of the chosen one. */
void Ov000_ApplyCameraAngles(Camera *camera) {
    Camera *chosen;
    int x, y, z;
    short sinX, cosX, sinY, cosY, sinZ, cosZ;
    int mode = camera->mode;

    if (mode == CAMERA_FREE) {
        return;
    }
    chosen = gOv000_Camera;
    switch (chosen->mode) {
    case CAMERA_FROM_POSITION:
    case CAMERA_FROM_POSITION_2:
    case CAMERA_BY_CALLBACK:
        x = (short)(u16)-chosen->angleX;
        y = (short)(u16)-chosen->angleY;
        z = chosen->angleZ;
        break;
    default:
        x = chosen->angleX;
        y = chosen->angleY;
        z = chosen->angleZ;
    }
    sinX = SINE((u16)x);
    cosX = COSINE((u16)x);
    sinY = SINE((u16)y);
    cosY = COSINE((u16)y);
    sinZ = SINE((u16)z);
    cosZ = COSINE((u16)z);

    switch (mode) {
    case CAMERA_AROUND_TARGET:
        camera->view.position.x = (cosX * camera->distance) >> 12;
        camera->view.position.y = (sinX * camera->distance) >> 12;
        camera->view.position.z = (cosX * camera->distance) >> 12;
        camera->view.position.x = ((camera->view.position.x * sinY) >> 12) + camera->view.target.x;
        camera->view.position.y = camera->view.position.y + camera->view.target.y;
        camera->view.position.z = ((camera->view.position.z * cosY) >> 12) + camera->view.target.z;
        break;
    case CAMERA_FROM_POSITION:
    case CAMERA_FROM_POSITION_2:
    case CAMERA_BY_CALLBACK:
        camera->view.target.x = (cosX * camera->distance) >> 12;
        camera->view.target.y = (sinX * camera->distance) >> 12;
        camera->view.target.z = (cosX * camera->distance) >> 12;
        camera->view.target.x = ((camera->view.target.x * sinY) >> 12) + camera->view.position.x;
        camera->view.target.y = camera->view.target.y + camera->view.position.y;
        {
            int depth = camera->view.target.z * cosY;

            camera->view.target.z = camera->view.position.z - (depth >> 12);
        }
        break;
    }
    camera->view.up.x = FX_MUL(sinZ, cosY);
    camera->view.up.y = cosZ;
    camera->view.up.z = -FX_MUL(sinZ, sinY);
}
