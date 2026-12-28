#include "../game/ov002_effect_steps.h"

/* Lists every card of one of the player's piles; filter is the area: Graveyard, Fusion Deck, removed
 * cards or Deck. */
void Ov002_ListCardsForEntireSelectedArea(int player, int unusedEffectId, int filter) {
    int i;
    int count;

    switch (filter) {
    case GRAVE:
        count = DUEL.players[player & 1].graveCount;
        break;
    case EXTRA_DECK:
        count = DUEL.players[player & 1].extraCount;
        break;
    case REMOVED:
        count = DUEL.players[player & 1].removedCount;
        break;
    case DECK:
        count = DUEL.players[player & 1].deckCount;
        break;
    }

    for (i = 0; i < count; i++) {
        Ov002_AddToCardList(player, filter, i);
    }
}
