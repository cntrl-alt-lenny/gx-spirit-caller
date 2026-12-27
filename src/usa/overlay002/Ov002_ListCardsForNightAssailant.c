#include "../game/ov002_duel.h"

extern int Card_GetFlipKind(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForNightAssailant(int side, int unused, int excluded)
{
    unsigned int i = 0;
    Ov002CardWord *p;
    int k;
    if (!(i < data_ov002_022cf08c.players[side & 1].graveCount)) {
        return;
    }
    k = 14;
    p = data_ov002_022cf08c.players[side & 1].grave;
    do {
        if (Card_GetFlipKind(p->id) == 1) {
            if (excluded != p->index * 2 + p->player) {
                Ov002_AddToCardList(side, k, i);
            }
        }
        i++;
        p++;
    } while (i < data_ov002_022cf08c.players[side & 1].graveCount);
}
