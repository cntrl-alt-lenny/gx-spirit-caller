#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int Ov002_CardHasAttribute(int a, int b);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForBigWaveSmallWave(int side, int unused1, int unused2)
{
    unsigned int i = 0;
    Ov002CardWord *p;
    int k;
    unsigned int id;
    if (!(i < data_ov002_022cf08c.players[side & 1].handCount)) {
        return;
    }
    k = 11;
    p = data_ov002_022cf08c.players[side & 1].hand;
    do {
        id = p->id;
        if (Card_IsMonster(id) != 0 && Ov002_CardHasAttribute(id, 3) != 0 && func_ov002_021ca360(side, id) != 0) {
            Ov002_AddToCardList(side, k, i);
        }
        i++;
        p++;
    } while (i < data_ov002_022cf08c.players[side & 1].handCount);
}
