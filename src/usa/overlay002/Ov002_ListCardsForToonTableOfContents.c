#include "../game/ov002_effect_steps.h"

extern int Card_HasToonName(int id);

void Ov002_ListCardsForToonTableOfContents(int player, int unusedEffectId, int unusedFilter) {
    u32 i = 0;

    if (DUEL.players[player & 1].deckCount > i) {
        do {
            if (Card_HasToonName(DUEL.players[player & 1].deck[i].id) != 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
            i++;
        } while (i < DUEL.players[player & 1].deckCount);
    }
}
