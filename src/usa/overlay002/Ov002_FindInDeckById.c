#include "../game/ov002_battle.h"

extern char gOv002_Duel_DeckCount[];
extern int Card_HasSameName(int first, int second);

/* Returns the Deck index of the first card with the same name as `id`, or -1. */
int Ov002_FindInDeckById(int player, int id) {
    int offset = PLAYER_OFFSET(player);
    unsigned int count = *(unsigned int *)(gOv002_Duel_DeckCount + offset);
    unsigned int i;
    for (i = 0; i < count; i++) {
        Ov002CardWord *deck = (Ov002CardWord *)((char *)&DUEL + offset + 0x260);
        Ov002Player *row = (Ov002Player *)((char *)&DUEL + offset);
        if (Card_HasSameName(deck[i].id, id) != 0)
            return i;
        count = row->deckCount;
    }
    return -1;
}
