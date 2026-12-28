#include "../game/ov002_effect_steps.h"

extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_GetUncappedSlotCounterCount(int player, int slot); /* the slot's counter, if it is uncapped */
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);

/* The card itself must be tributable and have counters, and the Deck must not be empty. */
int Ov002_CanActivateMiracleJurassicEgg(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CanTribute(effect->player, effect->player, effect->slot) == 0) {
        return 0;
    }
    if (Ov002_GetUncappedSlotCounterCount(effect->player, effect->slot) == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].deckCount == 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, context);
}
