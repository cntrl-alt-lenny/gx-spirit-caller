#include "../game/ov002_battle.h"
#include "../game/ov002_card_search.h"

extern int Card_HasSameName(int first, int second);

/* Returns the Deck index of the first card with the same name as `id`, or -1. */
int Ov002_FindInDeckByName(int player, int id) {
    int offset = PLAYER_OFFSET(player);
    unsigned int count = gOv002_Duel.players[player & 1].deckCount;
    unsigned int i;
    for (i = 0; i < count; i++) {
        Ov002CardWord *deck = (Ov002CardWord *)((char *)&DUEL + offset + 0x260);
        Ov002Player *row = (Ov002Player *)((char *)&DUEL + offset);
        if (Card_HasSameName(deck[i].id, id) != 0) {
            return i;
        }
        count = row->deckCount;
    }
    return -1;
}
