#include "../game/scene_random.h"
#include "../game/duelist.h"

typedef unsigned long long u64;

int Duelist_PickCard(int duelist) {
    int roll;
    int kind = 2;

    gRandom.seed = gRandom.multiplier * gRandom.seed + gRandom.increment;
    roll = (int)(((u64)(unsigned int)(gRandom.seed >> 32) * 101) >> 32);
    if (roll < 5) {
        kind = 0;
    } else if (roll < 30) {
        kind = 1;
    }
    return Duelist_PickCardOfKind(duelist, kind);
}
