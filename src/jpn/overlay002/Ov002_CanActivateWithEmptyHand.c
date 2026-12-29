#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateWithEmptyHand(Ov002Effect *effect) {
    int v = (int)gOv002_Duel.players[effect->player & 1].handCount;

    return v == 0;
}
