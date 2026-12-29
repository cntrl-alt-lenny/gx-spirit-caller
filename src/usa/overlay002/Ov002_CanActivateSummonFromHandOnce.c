#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_activation_summon.h"

int Ov002_CanActivateSummonFromHandOnce(Ov002Effect *effect, Ov002Effect *context) {
    u32 i;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (Ov002_CanActivateOncePerTurn(effect, context) == 0) {
        return 0;
    }
    i = 0;
    if (i < DUEL.players[effect->player & 1].handCount) {
        do {
            if (Ov002_CountListableCards(effect->player, effect->id, i) != 0) {
                return 1;
            }
            i++;
        } while (i < DUEL.players[effect->player & 1].handCount);
    }
    return 0;
}
