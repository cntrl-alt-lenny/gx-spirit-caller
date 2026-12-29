#include "../game/ov002_field.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_activation_summon.h"

int Ov002_CanActivateEnchantingFittingRoom(Ov002Effect *effect, Ov002Effect *previous) {
    u32 deckCount = DUEL.players[effect->player & 1].deckCount;

    if (deckCount < 4) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous);
}
