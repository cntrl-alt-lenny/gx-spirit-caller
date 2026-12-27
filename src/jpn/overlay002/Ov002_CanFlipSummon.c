#include "../game/ov002_duel.h"

extern int Ov002_CanChangeBattlePosition(int, int);
extern int func_ov002_021c9ee4(int arg0);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int func_020317e4(int x);
extern int Card_IsArchfiend(int id);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
int Ov002_CanFlipSummon(int a, int b)
{
    if (data_ov002_022cf08c.players[a & 1].slots[b].active != 0) return 0;
    if (Ov002_CanChangeBattlePosition(a,b) == 0) return 0;
    if (func_ov002_021c9ee4(a) == 0) return 0;
    { u32 id = data_ov002_022cf08c.players[a & 1].slots[b].card.id;
    switch (id) {
    case 0x158b:
    case 0x160f:
        if (Ov002_CountFaceUpCardsOf(a, id) != 0) return 0;
        break;
    case 0x164a: case 0x164b: case 0x164c: case 0x164d: case 0x164e: case 0x164f:
        if (Ov002_CountFaceUpCardsOf(a, func_020317e4(id)) == 0) return 0;
        break;
    case 0x1691:
        if (Ov002_CountFaceUpMonstersWhere(a,Card_IsArchfiend) == 0) return 0;
        break;
    }
    }
    return 1;
}
