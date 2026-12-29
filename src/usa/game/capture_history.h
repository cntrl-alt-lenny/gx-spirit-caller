#ifndef GAME_CAPTURE_HISTORY_H_
#define GAME_CAPTURE_HISTORY_H_

#include "../game/library_objects.h"

/* Snd_ApplyDelayedCrossfeed stores the contributions for the next 24 frames. */
typedef struct {
    int left, right;
} CaptureSamplePair;

/* The callback receives this layout. The linker names the history separately at +0x18. */
typedef struct {
    SndCaptureEffect effect;
    union {
        CaptureSamplePair history[24];
        int difference[2]; /* the two previous left minus right samples */
    };
} CaptureEffectState;

extern CaptureSamplePair gSndCaptureEffectHistory[24];

#endif
