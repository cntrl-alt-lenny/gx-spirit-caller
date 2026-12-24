#include "../game/ov002_duel.h"

extern unsigned int Card_GetAttribute(int id);
extern int Card_IsMonster(int x);
extern int Ov002_CardHasAttribute(int a, int b);
extern int Ov002_GoesToGrave(int arg0);
extern void Ov002_AddToCardList(int a, int b, int c);

void func_ov002_0224d730(int a, int b, int c)
{
    int id = data_ov002_022cf08c.players[a & 1].hand[c].id;
    if (Card_IsMonster(id) == 0) return;
    if (Ov002_CardHasAttribute(id, Card_GetAttribute(b)) == 0) return;
    if (Ov002_GoesToGrave(data_ov002_022cf08c.players[a & 1].hand[c].index * 2 + data_ov002_022cf08c.players[a & 1].hand[c].player) == 0) return;
    Ov002_AddToCardList(a, 0xb, c);
}
