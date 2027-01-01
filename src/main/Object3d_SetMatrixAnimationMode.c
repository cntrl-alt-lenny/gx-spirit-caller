#include "game/object_tracks.h"
#include "game/object_animation.h"
#include "game/object3d.h"

int Object3d_SetMatrixAnimationMode(Object3d *object, unsigned int mode, unsigned int frame,
    int loop) {
    if (object != 0 && object->matrixTracks != 0) {
        unsigned int i;
        unsigned int count = object->matrixTracks->count;

        for (i = 0; i < count; i++) {
            MatrixState *state = &((MatrixState *)object->matrixStates)[i];

            state->flags.on = -1;
            if (loop >= 0) {
                state->flags.loop = loop;
            }
            switch (mode) {
            case ANIMATION_REWIND:
                frame = 0;
                case ANIMATION_SET_FRAME: {
                    int j;

                    for (j = 0; j < MATRIX_CURVES; j++) {
                        state->values[j].tick = frame;
                        state->values[j].index = 0;
                    }
                    state->flags.frame = frame;
                }
            case ANIMATION_STOP:
                state->flags.forward = 0;
                state->flags.backward = 0;
                state->flags.stepForward = 0;
                state->flags.stepBackward = 0;
                break;
            case ANIMATION_NEW_FRAME:
                state->flags.done = 0;
                break;
            case ANIMATION_PLAY:
                state->flags.forward = -1;
                state->flags.backward = 0;
                state->flags.stepBackward = 0;
                break;
            case ANIMATION_PLAY_BACKWARD:
                state->flags.backward = -1;
                state->flags.forward = 0;
                state->flags.stepForward = 0;
                break;
            case ANIMATION_STEP:
                state->flags.stepForward = -1;
                state->flags.backward = 0;
                break;
            case ANIMATION_STEP_BACKWARD:
                state->flags.stepBackward = -1;
                state->flags.forward = 0;
                break;
            }
        }
        return 1;
    }
    return 0;
}
