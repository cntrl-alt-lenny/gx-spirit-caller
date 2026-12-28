#include "../game/ov002_effect_steps.h"

extern int Ov002_CanSpecialSummon(int player);

/* The filter of these lists is a place in the hand: one of the hand cards must be listed. */
int Ov002_CanActivateSummonByHandEntry(Ov002Effect *effect) {
    u32 handIndex;

    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    for (handIndex = 0; handIndex < DUEL.players[effect->player & 1].handCount; handIndex++) {
        if (Ov002_CountListableCards(effect->player, effect->id, handIndex) != 0) {
            return 1;
        }
    }
    return 0;
}
