#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

struct Other { char pad[0x300]; u32 flags; };

extern int data_ov002_022cd664[];
extern struct Other data_ov002_022cd888;
extern void Ov002_QueueSetPlayerFlag(int arg0, int arg1, int arg2);
extern void func_ov002_021b1490(int a, int b, void *c, int n);
void func_ov002_0227a80c(void) {
    int i;
    data_ov002_022cd220.phase = 0;
    data_ov002_022cd220.part1 = 0;
    data_ov002_022cd220.part2 = 0;
    data_ov002_022cd220.part3 = 0;
    data_ov002_022cd220.flag6 = 1;
    data_ov002_022cd220.flag7 = 0;
    for (i = 0; i < data_ov002_022cd220.count; i++) {
        u16 id = data_ov002_022cd220.list[i];
        Ov002Slot *r = &data_ov002_022cf08c.players[(u8)id & 1].slots[(u8)(id >> 8)];
        data_ov002_022cd220.refs[i] = r->card.index * 2 + r->card.player;
    }
    if (data_ov002_022cd220.active || (data_ov002_022cd220.flags & 4))
        Ov002_QueueSetPlayerFlag(((data_ov002_022cd220.flags & 0x10) > 0) ^ data_ov002_022cd220.player, 0x10, 1);
    if (data_ov002_022cd664[data_ov002_022cd220.player] == 2) {
        data_ov002_022cd220.flag7 = 1;
        func_ov002_021b1490(0x15, -1, &data_ov002_022cd220, 0x1c);
        data_ov002_022cd888.flags &= ~2;
    }
}
