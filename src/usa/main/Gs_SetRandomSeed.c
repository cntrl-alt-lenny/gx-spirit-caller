#include "../game/gs_service_data.h"
#include "../game/gs_encoding.h"

void Gs_SetRandomSeed(int seed) {
    int maskedSeed;
    if (seed != 0) {
        maskedSeed = seed & ~0x80000000;
    } else {
        maskedSeed = 1;
    }
    gGsRandomSeed = maskedSeed;
}
