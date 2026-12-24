/* Ov002_AddToRemoved: add a card to its player's removed cards. */
#include "../game/ov002_duel.h"

extern int Card_IsToken(int id);
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
void Ov002_AddToRemoved(const Ov002CardWord *card, int value)
{
    int player = card->player;
    int count = data_ov002_022cf08c.players[player & 1].removedCount;
    Ov002CardWord *dst = &data_ov002_022cf08c.players[player & 1].removed[count];
    if (card->id == 0) return;
    if (Card_IsToken(card->id) != 0) return;
    Ov002_CopyCardWord(dst, card);
    data_ov002_022cf08c.players[player & 1].removedValues[count] = value;
    data_ov002_022cf08c.players[player & 1].removedCount++;
}
