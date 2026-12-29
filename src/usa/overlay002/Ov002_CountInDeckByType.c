#include "../game/ov002_field.h"
#include "../game/ov002_card_search.h"

extern u32 Card_GetType(int id);

/* Cards of the given type in the player's Deck. */
s32 Ov002_CountInDeckByType(u32 player, u32 type) {
    u32 i;
    s32 count = 0;

    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        u32 cardType = Card_GetType(DUEL.players[player & 1].deck[i].id);

        if (type == cardType) {
            count++;
        }
    }
    return count;
}
