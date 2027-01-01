/* Play one of two sounds at random intervals. Their locations suggest bird calls. */
#include "game/scene.h"
#include "game/ov000_story.h"

typedef unsigned long long u64;

static inline u32 GetRandom(u32 limit) {
    gRandom.seed =
        gRandom.multiplier * gRandom.seed + gRandom.increment;
    return ((u64)(u32)(gRandom.seed >> 32) * limit) >> 32;
}

void Ov000_UpdateBirdAmbience(void) {
    Script *script = &gOv000_Script;
    int time = gOv000_Script_StateFromWorkBase.state.birdCallDelay;
    int other;

    switch (gOv000_Script_StateFromWorkBase.state.birdAmbience) {
    case BIRDS_SEAGULLS:
        if (time == 0) {
            other = GetRandom(2);
            time = (60 << other) + GetRandom(196);
            PLAY_SOUND(SOUND_SEAGULL + other);
        } else {
            time--;
        }
        break;
    case BIRDS_OWLS:
        if (time == 0) {
            other = GetRandom(2);
            time = 128 + GetRandom(129);
            PLAY_SOUND(SOUND_OWL + other);
        } else {
            time--;
        }
        break;
    }
    script->state.birdCallDelay = time;
}
