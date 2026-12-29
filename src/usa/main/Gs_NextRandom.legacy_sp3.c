#include "../game/gs_service_data.h"
#include "../game/gs_encoding.h"

int Gs_NextRandom(void) {
    return gGsRandomSeed = Gs_StepRandom(gGsRandomSeed);
}
