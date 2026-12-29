#include "../game/ov002_chain.h"
#include "../game/ov002_card_search.h"

extern u32 Card_GetType(int id);

/* The hand index of the first Spell, or -1. */
int Ov002_FindSpellInHand(int player) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].handCount; i++) {
        u16 id = DUEL.players[player & 1].hand[i].id;

        if (id != 0 && Card_GetType(id) == CARD_TYPE_SPELL) {
            return i;
        }
    }
    return -1;
}
