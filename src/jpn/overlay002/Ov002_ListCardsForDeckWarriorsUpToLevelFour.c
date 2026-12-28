#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern unsigned int Card_GetLevel(int id);
extern unsigned int Card_GetType(int id);

void Ov002_ListCardsForDeckWarriorsUpToLevelFour(int player, int unusedEffectId, int unusedFilter) {
    unsigned int i;

    i = 0;
    if (DUEL.players[player & 1].deckCount > i) {
        do {
            int id = DUEL.players[player & 1].deck[i].id;
            if (Card_IsMonster(id) && (int)Card_GetLevel(id) <= 4 && Card_GetType(id) == 0xf) {
                Ov002_AddToCardList(player, DECK, i);
            }
            i++;
        } while (i < DUEL.players[player & 1].deckCount);
    }
}
