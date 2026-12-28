#include "../game/script_objects.h"

/* Gives BG0, the layer of the 3D picture, the priority of the camera. */
int Script_SetCameraLayerPriority(ScriptCamera *camera) {
    REG_BG0CNT = (u16)((REG_BG0CNT & ~BGCNT_PRIORITY) | camera->priority);
    return 1;
}
