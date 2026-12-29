#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_field_counts.h"

/* The acting side needs a card in its Deck. Outside the Draw Phase, an active Protector of the
 * Sanctuary of the opponent of effect->player forbids the draw, also when swapPlayer is set. */
int Ov002_CanActivateDrawUnlessOpponentBlocks(Ov002Effect *effect) {
    int player = effect->player;
    int actingPlayer = (player ^ effect->swapPlayer) & 1;

    if (DUEL.players[actingPlayer].deckCount == 0) {
        return 0;
    }
    if (TURN.phase != DRAW_PHASE) {
        if (Ov002_CountActiveCardsOf(1 - player, PROTECTOR_OF_THE_SANCTUARY, -1) != 0) {
            return 0;
        }
    }
    return 1;
}
