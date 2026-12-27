#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetIcon(int id);

void Ov002_ListCardsForDeckFieldSpells(int player, int unusedEffectId, int unusedFilter) {
    unsigned int i = 0;
    Ov002CardWord *slot;

    if (DUEL.players[player & 1].deckCount <= i) {
        return;
    }
    slot = DUEL.players[player & 1].deck;
    do {
        if (Card_GetIcon(slot->id) == 2) {
            Ov002_AddToCardList(player, DECK, i);
        }
        i++;
        slot++;
    } while (i < DUEL.players[player & 1].deckCount);
}
