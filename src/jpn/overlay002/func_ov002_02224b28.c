#include "../game/ov002_duel.h"

struct Ov002Self { u16 f0; u16 bit0:1; u16 field5:5; u16 rest:10; };
struct Context { int player; char pad[0x18]; int index; };

extern struct Context gOv002_Battle;

extern int func_ov002_022574ac(void *arg0, int arg1);
extern int func_ov002_021d5918(struct Ov002Self *arg0, int arg1,
                               int arg2, u16 arg3, u16 arg4, u16 arg5);
int func_ov002_02224b28(struct Ov002Self *self, int arg1) {
    if ((data_ov002_022cf08c.flags & 1)) return 0;
    if (!((data_ov002_022cf08c.flags >> 1) & 1)) return 0;
    if (func_ov002_022574ac(self, arg1) != 2) return 0;
    if (data_ov002_022cf08c.players[gOv002_Battle.player & 1].slots[gOv002_Battle.index].card.id) {
        func_ov002_021d5918(self, gOv002_Battle.player, gOv002_Battle.index, (u16)((u8)self->bit0 | ((u8)self->field5 << 8)), 8, 0);
    }
    return 0;
}
