#include "../game/ov002_effect_steps.h"

/* Needs two cards in the Deck. Unless used through the Spell/Trap table, also at least four removed
 * cards and an empty Graveyard. */
int Ov002_CanActivateChaosGreed(Ov002Effect *effect) {
    int player = effect->player & 1;

    if (DUEL.players[player].deckCount < 2) {
        return 0;
    }
    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }
    if (DUEL.players[player].removedCount >= 4 && DUEL.players[player].graveCount == 0) {
        return 1;
    }
    return 0;
}
