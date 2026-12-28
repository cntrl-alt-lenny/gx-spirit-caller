#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetIcon(int id);

void Ov002_ListCardsForDeckEquipSpells(int player, int unusedCard, int unusedArg) {
    u32 i = 0;

    if (DUEL.players[player & 1].deckCount <= i) {
        return;
    }
    do {
        if (Card_GetIcon(DUEL.players[player & 1].deck[i].id) == 3) {
            Ov002_AddToCardList(player, DECK, i);
        }
        i++;
    } while (i < DUEL.players[player & 1].deckCount);
}
