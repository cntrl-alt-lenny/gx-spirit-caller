#ifndef GAME_SOUND_RAMP_H_
#define GAME_SOUND_RAMP_H_

typedef struct SoundRamp {
    int current;                    /* 8 fraction bits */
    int target;
    short step;
    short frames;                   /* left */
} SoundRamp;                        /* 0xc bytes */

typedef struct SoundShortRamp {
    short current;                  /* 8 fraction bits */
    short target;
    short step;
    short frames;                   /* left */
} SoundShortRamp;

typedef struct {
    SoundRamp ramp;
    unsigned short scale, pad0e;
} CategoryVolume;

enum { SOUND_CATEGORY_COUNT = 3 };

extern CategoryVolume gSoundCategoryVolumes[SOUND_CATEGORY_COUNT];
extern void Sound_InitTrackFade(SoundShortRamp *fade, int value);

#endif
