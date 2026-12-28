#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);

/* On an attack by a monster of type 18. The player needs a Deck, and both sides a free zone. */
int Ov002_CanActivateMagiciansCircle(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->event != EVENT_ATTACK) {
        return 0;
    }
    if (effect->value == 0) {
        return 0;
    }
    if (Ov002_GetSlotType(BATTLE.player, BATTLE.slot) != 18) {
        return 0;
    }
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].deckCount == 0) {
        return 0;
    }
    return Ov002_CountFreeMonsterZonesFor(effect, 1 - effect->player) != 0;
}
