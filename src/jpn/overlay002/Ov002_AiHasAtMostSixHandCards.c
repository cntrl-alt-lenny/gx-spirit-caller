#include "../game/ov002_ai.h"

extern char gOv002_HandCounts[];

int Ov002_AiHasAtMostSixHandCards(Ov002Effect *effect) {
    unsigned int handCount = *(unsigned int *)(gOv002_HandCounts + (effect->player & 1) *
            (int)sizeof(Ov002Player));
    return handCount <= 6;
}
