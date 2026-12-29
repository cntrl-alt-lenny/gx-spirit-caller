#include "../game/ov002_ai.h"

int Ov002_AiHasAtMostSixHandCards(Ov002Effect *effect) {
    unsigned int handCount = gOv002_Duel.players[effect->player & 1].handCount;
    return handCount <= 6;
}
