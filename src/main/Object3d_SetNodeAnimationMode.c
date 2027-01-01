#include "game/object_animation.h"
#include "game/object3d.h"

int Object3d_SetNodeAnimationMode(Object3d *object, int mode, unsigned int frame, int loop) {
    if (object != 0 && object->nodeAnimation != 0) {
        object->nodeAnimationOn = 1;
        object->nodesLoop = loop;       /* also when negative, unlike the four other kinds */
        switch (mode) {
        case ANIMATION_REWIND:
            frame = 0;
        case ANIMATION_SET_FRAME:
            object->nodeFrame = frame;
        case ANIMATION_STOP:
            object->nodesForward = 0;
            object->nodesBackward = 0;
            object->nodesStepForward = 0;
            object->nodesStepBackward = 0;
            break;
        case ANIMATION_PLAY:
            object->nodesForward = 1;
            object->nodesBackward = 0;
            object->nodesStepBackward = 0;
            break;
        case ANIMATION_PLAY_BACKWARD:
            object->nodesBackward = 1;
            object->nodesForward = 0;
            object->nodesStepForward = 0;
            break;
        case ANIMATION_STEP:
            object->nodesStepForward = 1;
            object->nodesBackward = 0;
            break;
        case ANIMATION_STEP_BACKWARD:
            object->nodesStepBackward = 1;
            object->nodesForward = 0;
            break;
        }
        return 1;
    }
    return 0;
}
