#include "../game/ov002_field.h"
#include "../game/ov002_effect.h"

extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateLevelModulation(Ov002Effect *effect, Ov002Effect *previous) {
    u32 deckCount = DUEL.players[(1 - effect->player) & 1].deckCount;

    if (deckCount < 2) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonFromList(effect, previous);
}
