#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Card_GetFrame(int id);

/* Lists the monsters in the Deck with card frame 2. */
void Ov002_ListCardsForDeckFrameTwoMonsters(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        int id = DUEL.players[player & 1].deck[i].id;

        if (Card_IsMonster(id) != 0) {
            if (Card_GetFrame(id) == 2) {
                Ov002_AddToCardList(player, DECK, i);
            }
        }
    }
}
