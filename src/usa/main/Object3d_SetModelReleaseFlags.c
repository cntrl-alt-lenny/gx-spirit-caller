#include "../game/object3d.h"

int Object3d_SetModelReleaseFlags(Object3d *object) {
    if (object == 0) {
        return 0;
    }
    object->ready = 0;
    object->removing = 1;
    object->removalFrames = 0;
    return 1;
}
