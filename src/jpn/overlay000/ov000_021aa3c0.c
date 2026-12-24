#include "../game/ov000_core.h"

void Ov000_SetCameraCallback(CameraCallback callback) {
    gOv000_Camera->callback = callback;
}
