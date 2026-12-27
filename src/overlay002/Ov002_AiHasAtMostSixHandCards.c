#include "game/ov002_ai.h"

extern char data_ov002_022cf178[];

int Ov002_AiHasAtMostSixHandCards(Ov002Effect *effect) {
    unsigned int handCount = *(unsigned int *)(data_ov002_022cf178 + (effect->player & 1) *
            (int)sizeof(Ov002Player));
    return handCount <= 6;
}
