#include "game/object_tracks.h"
#include "game/object_animation.h"
#include "game/object3d.h"

int Object3d_SetVisibilityFrameMode(Object3d *object, unsigned int mode, int frame, int loop) {
    if (object != 0 && object->visibilityTracks != 0) {
        unsigned int i;
        int j;
        unsigned int count;
        VisibilityTrack *track;
        FrameState *state;

        count = object->visibilityTracks->count;
        for (i = 0; i < count; i++) {
            FrameState *entries = object->visibilityStates;
            track = object->visibilityTracks->tracks[i];
            state = &entries[i];
            state->on = -1;
            if (loop >= 0) {
                state->loop = loop;
            }
            switch (mode) {
            case ANIMATION_REWIND:
                frame = 0;
                case ANIMATION_SET_FRAME: {
                    state->pos.index = 0;
                    for (j = 0; j < track->keyCount - 1; j++) {
                        if (track->frames[j + 1] > frame) {
                            break;
                        }
                        state->pos.index++;
                    }
                    state->pos.previous = 0;
                    state->pos.tick = frame;
                }
            case ANIMATION_STOP:
                state->forward = 0;
                state->backward = 0;
                state->stepForward = 0;
                state->stepBackward = 0;
                break;
            case ANIMATION_NEW_FRAME:
                state->done = 0;
                break;
            case ANIMATION_PLAY:
                state->forward = -1;
                state->backward = 0;
                state->stepBackward = 0;
                break;
            case ANIMATION_PLAY_BACKWARD:
                state->backward = -1;
                state->forward = 0;
                state->stepForward = 0;
                break;
            case ANIMATION_STEP:
                state->stepForward = -1;
                state->backward = 0;
                break;
            case ANIMATION_STEP_BACKWARD:
                state->stepBackward = -1;
                state->forward = 0;
                break;
            }
        }
        return 1;
    }
    return 0;
}
