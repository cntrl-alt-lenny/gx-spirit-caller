#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern unsigned int Card_GetLevel(int id);
extern unsigned int Card_GetType(int id);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void func_ov002_0224eca4(int side, int unused1, int unused2)
{
    unsigned int i = 0;
    Ov002CardWord *p;
    int k;
    unsigned int id;
    if (!(i < data_ov002_022cf08c.players[side & 1].deckCount)) {
        return;
    }
    k = 13;
    p = data_ov002_022cf08c.players[side & 1].deck;
    do {
        id = p->id;
        if (Card_IsMonster(id) != 0 && Card_GetType(id) == 11 && (int)Card_GetLevel(id) <= 3) {
            if (func_ov002_021ca360(side, id) != 0) {
                Ov002_AddToCardList(side, k, i);
            }
        }
        i++;
        p++;
    } while (i < data_ov002_022cf08c.players[side & 1].deckCount);
}
