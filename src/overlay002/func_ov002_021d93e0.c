#include "game/ov002_duel.h"

extern int Ov002_GetSlotCardId(int, int);
extern int func_020312a0(int);
extern void Ov002_QueueCommand(u16 a, u16 b, u16 c, u16 d);

void func_ov002_021d93e0(int a, int b, int c)
{
    int v;

    if (func_020312a0(Ov002_GetSlotCardId(a, b)) == 0) {
        return;
    }
    v = data_ov002_022cf16c.players[a & 1].slots[b].counter;
    if (c > 0) {
        Ov002_QueueCommand((a != 0 ? 0x8000 : 0) | 0x3c, b, (short)c, 1);
    } else if (v > 0) {
        Ov002_QueueCommand((a != 0 ? 0x8000 : 0) | 0x3c, b, (short)c, 1);
    }
}
