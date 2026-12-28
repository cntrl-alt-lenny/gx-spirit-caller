#include "../game/ov002_effect_steps.h"

extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);

void Ov002_ListCardsForDeckSummonByExactId(int player, int effectId, int unusedFilter) {
    u32 i;

    if (effectId == 0x15b6) {
        effectId = 0x15b7;
    }
    i = 0;
    if (DUEL.players[player & 1].deckCount > i) {
        do {
            if (effectId == DUEL.players[player & 1].deck[i].id && Ov002_IsSummonTypeAndAttributeAllowed(player,
                    effectId)) {
                Ov002_AddToCardList(player, DECK, i);
            }
            i++;
        } while (i < DUEL.players[player & 1].deckCount);
    }
}
