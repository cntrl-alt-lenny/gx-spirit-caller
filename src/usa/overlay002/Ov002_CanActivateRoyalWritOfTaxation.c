#include "../game/ov002_effect_steps.h"

/* In the opponent's Standby Phase, if they have a card in hand. */
int Ov002_CanActivateRoyalWritOfTaxation(Ov002Effect *effect) {
    int player = effect->player;

    if (TURN.turnPlayer == player) {
        return 0;
    }
    if (TURN.phase != STANDBY_PHASE) {
        return 0;
    }
    return DUEL.players[(1 - player) & 1].handCount != 0;
}
