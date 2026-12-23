/* func_ov002_021c2abc: add a card to its player's removed cards. */
#include "game/ov002_duel.h"

extern int func_0202e2f8(int id);
extern void func_ov002_021b91c4(Ov002CardWord *dst, const Ov002CardWord *src);
void func_ov002_021c2abc(const Ov002CardWord *card, int value)
{
    int player = card->player;
    int count = data_ov002_022cf16c.players[player & 1].removedCount;
    Ov002CardWord *dst = &data_ov002_022cf16c.players[player & 1].removed[count];
    if (card->id == 0) return;
    if (func_0202e2f8(card->id) != 0) return;
    func_ov002_021b91c4(dst, card);
    data_ov002_022cf16c.players[player & 1].removedValues[count] = value;
    data_ov002_022cf16c.players[player & 1].removedCount++;
}
