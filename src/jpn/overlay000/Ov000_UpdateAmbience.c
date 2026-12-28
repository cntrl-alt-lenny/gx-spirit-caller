/* Plays one of the two sounds of the ambience again and again, after a random time. */
#include "../game/ov000_story.h"

typedef unsigned long long u64;

/* Random numbers */
extern struct {
    u64 state, multiplier, increment;
} gRandom;

static inline u32 GetRandom(u32 limit) {
    gRandom.state =
        gRandom.multiplier * gRandom.state + gRandom.increment;
    return ((u64)(u32)(gRandom.state >> 32) * limit) >> 32;
}

void Ov000_UpdateAmbience(void) {
    Script *script = &gOv000_Script;
    int time = data_ov000_021c8b60.state.ambienceTime;
    int other;

    switch (data_ov000_021c8b60.state.ambience) {
    case BIRDS_SEAGULLS:
        if (time == 0) {
            other = GetRandom(2);
            time = (60 << other) + GetRandom(196);
            PLAY_SOUND(0xc1 + other);
        } else {
            time--;
        }
        break;
    case BIRDS_OWLS:
        if (time == 0) {
            other = GetRandom(2);
            time = 128 + GetRandom(129);
            PLAY_SOUND(0xc4 + other);
        } else {
            time--;
        }
        break;
    }
    script->state.ambienceTime = time;
}
