#include "../game/ov002_duel.h"

extern int func_ov002_021bd868(int, int);
extern int func_ov002_021c9ee4(int arg0);
extern int func_ov002_021bb82c(int player, int id);
extern int func_020317e4(int x);
extern int func_0202e3d8(int);
extern int func_ov002_021bbf20(int player, int (*fn)(int));
int func_ov002_021bdbb4(int a, int b)
{
    if (data_ov002_022cf08c.players[a & 1].slots[b].active != 0) return 0;
    if (func_ov002_021bd868(a,b) == 0) return 0;
    if (func_ov002_021c9ee4(a) == 0) return 0;
    { u32 id = data_ov002_022cf08c.players[a & 1].slots[b].card.id;
    switch (id) {
    case 0x158b:
    case 0x160f:
        if (func_ov002_021bb82c(a, id) != 0) return 0;
        break;
    case 0x164a: case 0x164b: case 0x164c: case 0x164d: case 0x164e: case 0x164f:
        if (func_ov002_021bb82c(a, func_020317e4(id)) == 0) return 0;
        break;
    case 0x1691:
        if (func_ov002_021bbf20(a,func_0202e3d8) == 0) return 0;
        break;
    }
    }
    return 1;
}
