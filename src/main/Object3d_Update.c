#include "game/object_tracks.h"
#include "game/object_animation.h"
#include "game/object_model.h"
#include "game/object3d.h"

/* The playback state of the node animation: the word after Object3d.nodeAnimation.
 * Direct Object3d field access changes the node loop from 768 words to 773. */
typedef struct {
    signed int on : 1, forward : 1, backward : 1, stepForward : 1, stepBackward : 1,
        loop : 1, frame : 16, rest : 10;
} NodePlayback;

extern void Object3d_ProcessRemoval(Object3d *object);

/* Steps every animation of every object by one frame, forward or back; a single step ends
 * after it. Objects that are being uploaded are skipped. A matrix animation with no track list
 * also skips texture and visibility updates. */
void Object3d_Update(void) {
    int n, j;
    unsigned int i;

    for (n = 0; n < gObject3dState.count; n++) {
        Object3d *object = &gObject3dState.objects[n];

        if (object->removing) {
            Object3d_ProcessRemoval(object);
        }
        if ((object->parent && object->parent->uploading) || object->uploading) {
            continue;
        }
        Object3d_SetColourAnimationMode(object, ANIMATION_NEW_FRAME, 0, -1);
        Object3d_SetMatrixAnimationMode(object, ANIMATION_NEW_FRAME, 0, -1);
        Object3d_SetTextureFrameMode(object, ANIMATION_NEW_FRAME, 0, -1);
        Object3d_SetVisibilityFrameMode(object, ANIMATION_NEW_FRAME, 0, -1);
        /* Node animation: one frame forward or back. */
        if (object->nodeAnimation && object->nodeAnimationOn) {
            NodePlayback *playback = (NodePlayback *)(&object->nodeAnimation + 1);
            int old = playback->frame;
            int count = object->nodeAnimation->frameCount;

            if (playback->forward || playback->stepForward) {
                playback->frame++;
                if (playback->frame >= count) {
                    if (playback->loop) {
                        playback->frame = 0;
                    } else {
                        playback->frame = old;
                    }
                }
            } else if (playback->backward || playback->stepBackward) {
                playback->frame--;
                if (playback->frame < 0) {
                    if (playback->loop) {
                        playback->frame = count - 1;
                    } else {
                        playback->frame = old;
                    }
                }
            }
            if (playback->stepForward || playback->stepBackward) {
                playback->forward = 0;
                playback->backward = 0;
                playback->stepForward = 0;
                playback->stepBackward = 0;
            }
        }
        /* Colour tracks, one per material. */
        if (object->colourTracks) {
            for (i = 0; i < object->colourTracks->count; i++) {
                ColourState *state = &((ColourState *)object->colourStates)[i];
                ColourTrack *track = object->colourTracks->tracks[i];

                if (track && track->active && !state->flags.done) {
                    for (j = 0; j < COLOUR_CURVES; j++) {
                        ColourCurve *curve = track->curves[j];
                        int old = state->values[j].frame;

                        if (state->flags.forward || state->flags.stepForward) {
                            state->values[j].frame++;
                        }
                        if (state->flags.backward || state->flags.stepBackward) {
                            state->values[j].frame--;
                        }
                        if (state->values[j].frame < 0) {
                            if (state->flags.loop) {
                                state->values[j].frame = curve->count * curve->duration - 1;
                            } else {
                                state->values[j].frame = old;
                            }
                        }
                        if (state->values[j].frame >= curve->count * curve->duration) {
                            if (state->flags.loop) {
                                state->values[j].frame = 0;
                            } else {
                                state->values[j].frame = old;
                            }
                        }
                    }
                    state->flags.done = 1;
                    if (state->flags.stepForward) {
                        state->flags.stepForward = 0;
                        state->flags.forward = 0;
                        state->flags.stepBackward = 0;
                        state->flags.backward = 0;
                    }
                    if (state->flags.stepBackward) {
                        state->flags.stepForward = 0;
                        state->flags.forward = 0;
                        state->flags.stepBackward = 0;
                        state->flags.backward = 0;
                    }
                }
            }
        }
        /* Texture matrix tracks: each curve has its own key and a tick within it. */
        if (object->matrixTracks) {
            MatrixTrack **tracks = object->matrixTracks->tracks;

            if (!tracks) {
                continue;
            }
            for (i = 0; i < object->matrixTracks->count; i++) {
                MatrixState *state = &((MatrixState *)object->matrixStates)[i];

                if (tracks[i] && tracks[i]->active && !state->flags.done && state->flags.on) {
                    for (j = 0; j < MATRIX_CURVES; j++) {
                        if (state->flags.forward || state->flags.stepForward) {
                            short tick = state->values[j].tick;
                            short index = state->values[j].index;

                            state->values[j].tick++;
                            if (state->values[j].tick >=
                                tracks[i]->curves[j]->durations[state->values[j].index]) {
                                state->values[j].tick = 0;
                                state->values[j].index++;
                                if (state->values[j].index >=
                                    (u32)tracks[i]->curves[j]->keyCount) {
                                    if (state->flags.loop) {
                                        state->values[j].index = 0;
                                    } else {
                                        state->values[j].tick = tick;
                                        state->values[j].index = index;
                                    }
                                }
                            }
                        } else if (state->flags.backward || state->flags.stepBackward) {
                            int wrapped = 0;
                            short tick = state->values[j].tick;
                            short index = state->values[j].index;

                            state->values[j].tick--;
                            if (state->values[j].tick < 0) {
                                state->values[j].index--;
                                if (state->values[j].index < 0) {
                                    wrapped = 1;
                                    state->values[j].index =
                                        (u32)tracks[i]->curves[j]->keyCount - 1;
                                }
                                state->values[j].tick =
                                    tracks[i]->curves[j]->durations[state->values[j].index] - 1;
                                if (!state->flags.loop && wrapped) {
                                    state->values[j].tick = tick;
                                    state->values[j].index = index;
                                }
                            }
                        }
                    }
                    state->flags.done = 1;
                    if (state->flags.stepForward || state->flags.stepBackward) {
                        state->flags.stepForward = 0;
                        state->flags.stepBackward = 0;
                        state->flags.forward = 0;
                        state->flags.backward = 0;
                    }
                }
            }
        }
        /* Texture tracks: the next key when its frame is reached. */
        if (object->textureTracks) {
            for (i = 0; i < object->textureTracks->count; i++) {
                TextureTrack *track = object->textureTracks->tracks[i];
                FrameState *state = &((FrameState *)object->textureStates)[i];

                if (state->on && !state->done) {
                    if (track) {
                        TrackPosition *pos = &state->pos;

                        if (state->forward || state->stepForward) {
                            int limit;

                            pos->tick++;
                            if (pos->index < track->keyCount - 1) {
                                limit = track->frames[pos->index + 1];
                            } else {
                                limit = track->frameCount;
                            }
                            if (pos->tick >= limit) {
                                pos->index++;
                                pos->previous = 0;
                                if (pos->index >= track->keyCount) {
                                    pos->index = track->keyCount - 1;
                                    if (state->loop) {
                                        pos->tick = 0;
                                        pos->index = 0;
                                    } else {
                                        pos->tick--;
                                    }
                                }
                            }
                        } else if (state->backward || state->stepBackward) {
                            int limit;

                            pos->previous--;
                            pos->tick--;
                            if (pos->index > 0) {
                                limit = track->frames[pos->index];
                            } else {
                                limit = 0;
                            }
                            if (pos->tick < limit) {
                                pos->index--;
                                if (pos->index < 0) {
                                    pos->index = 0;
                                    if (state->loop) {
                                        pos->tick = track->frameCount;
                                        pos->index = track->keyCount - 1;
                                    } else {
                                        pos->tick++;
                                    }
                                }
                                pos->previous = 0;
                            }
                        }
                    }
                    state->done = 1;
                    if (state->stepForward || state->stepBackward) {
                        state->stepForward = 0;
                        state->stepBackward = 0;
                        state->forward = 0;
                        state->backward = 0;
                    }
                }
            }
        }
        /* Visibility tracks: the same walk. */
        if (object->visibilityTracks) {
            VisibilityTrack *track;
            unsigned int i;         /* its own i: the original keeps a second counter here */

            for (i = 0; i < object->visibilityTracks->count; i++) {
                track = object->visibilityTracks->tracks[i];
                FrameState *state = &((FrameState *)object->visibilityStates)[i];

                if (state->on && !state->done) {
                    if (track) {
                        TrackPosition *pos = &state->pos;

                        if (state->forward || state->stepForward) {
                            int limit;

                            pos->tick++;
                            if (pos->index < track->keyCount - 1) {
                                limit = track->frames[pos->index + 1];
                            } else {
                                limit = track->frameCount;
                            }
                            if (pos->tick >= limit) {
                                pos->index++;
                                pos->previous = 0;
                                if (pos->index >= track->keyCount) {
                                    pos->index = track->keyCount - 1;
                                    if (state->loop) {
                                        pos->tick = 0;
                                        pos->index = 0;
                                    } else {
                                        pos->tick--;
                                    }
                                }
                            }
                        } else if (state->backward || state->stepBackward) {
                            int limit;

                            pos->previous--;
                            pos->tick--;
                            if (pos->index > 0) {
                                limit = track->frames[pos->index];
                            } else {
                                limit = 0;
                            }
                            if (pos->tick < limit) {
                                pos->index--;
                                if (pos->index < 0) {
                                    pos->index = 0;
                                    if (state->loop) {
                                        pos->tick = track->frameCount;
                                        pos->index = track->keyCount - 1;
                                    } else {
                                        pos->tick++;
                                    }
                                }
                                pos->previous = 0;
                            }
                        }
                    }
                    state->done = 1;
                    if (state->stepForward || state->stepBackward) {
                        state->stepForward = 0;
                        state->stepBackward = 0;
                        state->forward = 0;
                        state->backward = 0;
                    }
                }
            }
        }
    }
}
