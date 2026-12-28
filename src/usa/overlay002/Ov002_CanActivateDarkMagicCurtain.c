#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);

/* Needs a card in the deck and room for the summon. Unless the event is 35, bit 16 of the player's
 * flags must also be clear. */
int Ov002_CanActivateDarkMagicCurtain(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].deckCount == 0) {
        return 0;
    }
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE &&
            ((SLOT(effect->player, PLAYER_EFFECTS).flags >> 16) & 1)) {
        return 0;
    }
    return 1;
}
