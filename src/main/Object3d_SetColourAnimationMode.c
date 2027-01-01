#include "game/object_tracks.h"
#include "game/object_animation.h"
#include "game/object3d.h"

int Object3d_SetColourAnimationMode(Object3d *object, unsigned int mode, int frame, int loop) {
    if (object != 0 && object->colourTracks != 0) {
        unsigned int i;
        unsigned int trackCount = object->colourTracks->count;

        for (i = 0; i < trackCount; i++) {
            ColourState *entries = object->colourStates;
            int j;
            ColourState *state = &entries[i];

            state->flags.on = -1;
            if (loop >= 0) {
                state->flags.loop = loop;
            }
            switch (mode) {
            case ANIMATION_REWIND:
                frame = 0;
                case ANIMATION_SET_FRAME: {
                    for (j = 0; j < COLOUR_CURVES; j++) {
                        ColourCurve *curve = object->colourTracks->tracks[i]->curves[j];
                        int duration = curve->duration;
                        int count = curve->count;

                        if (duration > 0 && frame < duration * count) {
                            state->values[j].frame = frame;
                            state->values[j].index = frame / duration;
                        } else {
                            state->values[j].frame = 0;
                            state->values[j].index = 0;
                        }
                    }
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
