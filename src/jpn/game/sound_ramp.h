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

extern CategoryVolume gSoundCategoryVolumes[3];
extern void Sound_InitTrackFade(SoundShortRamp *fade, int value);

typedef struct {
    unsigned short value;
    char pad02[sizeof(CategoryVolume) - sizeof(unsigned short)];
} CategoryScale;

extern CategoryScale gSoundCategoryVolumes_Scale[];

#endif
