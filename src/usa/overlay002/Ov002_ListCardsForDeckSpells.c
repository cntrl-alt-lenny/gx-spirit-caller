#include "../game/ov002_effect_steps.h"

extern u32 Card_GetType(int id);

void Ov002_ListCardsForDeckSpells(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        if (Card_GetType(DUEL.players[player & 1].deck[i].id) == CARD_TYPE_SPELL) {
            Ov002_AddToCardList(player, DECK, i);
        }
    }
}
