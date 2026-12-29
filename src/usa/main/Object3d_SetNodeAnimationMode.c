#include "../game/object_animation.h"
#include "../game/object3d.h"

int Object3d_SetNodeAnimationMode(Object3d *object, int mode, unsigned int val, int flag) {
    if (object != 0 && object->nodeAnimation != 0) {
        object->nodeAnimationOn = 1;
        object->nodesLoop = flag;
        switch (mode) {
        case 0:
            val = 0;
        case 6:
            object->nodeFrame = val;
        case 5:
            object->nodesForward = 0;
            object->nodesBackward = 0;
            object->nodesStepForward = 0;
            object->nodesStepBackward = 0;
            break;
        case 1:
            object->nodesForward = 1;
            object->nodesBackward = 0;
            object->nodesStepBackward = 0;
            break;
        case 2:
            object->nodesBackward = 1;
            object->nodesForward = 0;
            object->nodesStepForward = 0;
            break;
        case 3:
            object->nodesStepForward = 1;
            object->nodesBackward = 0;
            break;
        case 4:
            object->nodesStepBackward = 1;
            object->nodesForward = 0;
            break;
        }
        return 1;
    }
    return 0;
}
