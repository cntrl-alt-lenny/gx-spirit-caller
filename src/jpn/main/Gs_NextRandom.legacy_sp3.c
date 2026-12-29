#include "../game/gs_encoding.h"

extern int gGsRandomSeed;

int Gs_NextRandom(void) {
    return gGsRandomSeed = Gs_StepRandom(gGsRandomSeed);
}
