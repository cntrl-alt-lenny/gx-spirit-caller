#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

/* The player's own field slot holds The Sanctuary in the Sky, and the player has at least twice the
 * life points of the opponent. */
int Ov002_AiUsesCard5951(Ov002Effect *effect) {
    int player = effect->player;

    if (DUEL.players[player & 1].slots[FIELD_SLOT].card.id != THE_SANCTUARY_IN_THE_SKY) {
        return 0;
    }
    return DUEL.players[player & 1].lifePoints >= DUEL.players[(1 - player) & 1].lifePoints * 2;
}
