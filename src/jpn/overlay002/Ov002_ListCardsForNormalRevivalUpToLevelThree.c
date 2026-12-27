#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int Card_GetFrame(int id);
extern int Card_GetLevel(int id);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForNormalRevivalUpToLevelThree(int side, int unused1, int unused2)
{
    unsigned int i = 0;
    Ov002CardWord *p;
    int k;
    unsigned int id;

    if (!(i < (unsigned int)data_ov002_022cf08c.players[side & 1].graveCount)) {
        return;
    }
    k = 14;
    p = data_ov002_022cf08c.players[side & 1].grave;
    do {
        id = p->id;
        if (Card_IsMonster(id) != 0 && Card_GetFrame(id) == 0 && Card_GetLevel(id) <= 3) {
            if (func_ov002_021c3304(side, side, i) != 0) {
                Ov002_AddToCardList(side, k, i);
            }
        }
        i++;
        p++;
    } while (i < data_ov002_022cf08c.players[side & 1].graveCount);
}
