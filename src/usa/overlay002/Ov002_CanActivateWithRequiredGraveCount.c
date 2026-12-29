#include "../game/ov002_effect_steps.h"

int Ov002_CanActivateWithRequiredGraveCount(Ov002Effect *effect) {
    int threshold = 1;

    switch (effect->id) {
    case BLASTING_THE_RUINS:
        threshold = 30;
        break;
    case EXCHANGE_OF_THE_SPIRIT:
        threshold = 15;
        break;
    }
    unsigned graveCount = gOv002_Duel.players[effect->player & 1].graveCount;
    return graveCount >= (unsigned)threshold;
}
