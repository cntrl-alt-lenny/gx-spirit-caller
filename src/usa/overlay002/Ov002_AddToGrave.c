#include "../game/ov002_battle.h"

extern int Card_IsToken(int id);
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
extern char gOv002_Duel_GraveCount[];      /* graveCount of the first player */

/* Adds a card to the Graveyard of its own player. An empty word and a token are not added. */
void Ov002_AddToGrave(const Ov002CardWord *card) {
    int row = PLAYER_OFFSET(card->player);
    int *graveCount = (int *)(gOv002_Duel_GraveCount + row);
    Ov002CardWord *dst = &((Ov002Player *)((char *)&DUEL + row))->grave[*graveCount];

    if (card->id == 0) {
        return;
    }
    if (Card_IsToken(card->id) != 0) {
        return;
    }
    Ov002_CopyCardWord(dst, card);
    *(int *)(gOv002_Duel_GraveCount + row) += 1;
}
