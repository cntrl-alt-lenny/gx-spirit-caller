#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

struct Other { char pad[0x300]; u32 flags; };

extern int data_ov002_022cd744[];
extern struct Other data_ov002_022cd968;
extern void Ov002_QueueSetPlayerFlag(int arg0, int arg1, int arg2);
extern void func_ov002_021b1570(int a, int b, void *c, int n);
void func_ov002_0227a8fc(void) {
    int i;
    data_ov002_022cd300.phase = 0;
    data_ov002_022cd300.part1 = 0;
    data_ov002_022cd300.part2 = 0;
    data_ov002_022cd300.part3 = 0;
    data_ov002_022cd300.flag6 = 1;
    data_ov002_022cd300.flag7 = 0;
    for (i = 0; i < data_ov002_022cd300.count; i++) {
        u16 id = data_ov002_022cd300.list[i];
        Ov002Slot *r = &data_ov002_022cf16c.players[(u8)id & 1].slots[(u8)(id >> 8)];
        data_ov002_022cd300.refs[i] = r->card.index * 2 + r->card.player;
    }
    if (data_ov002_022cd300.active || (data_ov002_022cd300.flags & 4))
        Ov002_QueueSetPlayerFlag(((data_ov002_022cd300.flags & 0x10) > 0) ^ data_ov002_022cd300.player, 0x10, 1);
    if (data_ov002_022cd744[data_ov002_022cd300.player] == 2) {
        data_ov002_022cd300.flag7 = 1;
        func_ov002_021b1570(0x15, -1, &data_ov002_022cd300, 0x1c);
        data_ov002_022cd968.flags &= ~2;
    }
}
