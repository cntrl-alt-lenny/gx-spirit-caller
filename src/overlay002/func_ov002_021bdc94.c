#include "game/ov002_duel.h"

extern int func_ov002_021bd948(int, int);
extern int func_ov002_021c9fc4(int arg0);
extern int func_ov002_021bb90c(int player, int id);
extern int func_02031838(int x);
extern int func_0202e42c(int);
extern int func_ov002_021bc000(int player, int (*fn)(int));
int func_ov002_021bdc94(int a, int b)
{
    if (data_ov002_022cf16c.players[a & 1].slots[b].active != 0) return 0;
    if (func_ov002_021bd948(a,b) == 0) return 0;
    if (func_ov002_021c9fc4(a) == 0) return 0;
    { u32 id = data_ov002_022cf16c.players[a & 1].slots[b].card.id;
    switch (id) {
    case 0x158b:
    case 0x160f:
        if (func_ov002_021bb90c(a, id) != 0) return 0;
        break;
    case 0x164a: case 0x164b: case 0x164c: case 0x164d: case 0x164e: case 0x164f:
        if (func_ov002_021bb90c(a, func_02031838(id)) == 0) return 0;
        break;
    case 0x1691:
        if (func_ov002_021bc000(a,func_0202e42c) == 0) return 0;
        break;
    }
    }
    return 1;
}
