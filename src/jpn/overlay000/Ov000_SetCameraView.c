#include "../game/ov000_core.h"

void Ov000_SetCameraView(Vec3 target, Vec3 position) {
    CameraView *view = &gOv000_Camera->view;

    view->target = target;
    view->position = position;
}
