#include "../game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern int Card_GetFrame(int x);
extern int Card_GetLevel(int x);
extern int func_ov002_021c3304(int a, int b, int c);
extern void Ov002_AddToCardList(int a, int b, int c);

void func_ov002_0224df30(int side, int unused1, int unused2)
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
