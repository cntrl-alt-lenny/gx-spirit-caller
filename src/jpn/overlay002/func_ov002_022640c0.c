#include "../game/ov002_duel.h"

extern int func_ov002_021b3dec(int arg0, int arg1, int arg2);
extern int func_ov002_021c1d40(int a, int b, int c);
extern int func_ov002_021de4e4(int a, int b, int c);
extern void func_ov002_021d5a90(int arg0, int arg1, int arg2, int arg3);
int func_ov002_022640c0(u32 a)
{
    while (data_ov002_022cf08c.scanIndex < 10) {
        u32 i = data_ov002_022cf08c.scanIndex;
        int side;
        int slot;
        side = a ^ (i / 5);
        slot = data_ov002_022cf08c.scanIndex % 5;
        if (data_ov002_022cf08c.players[side & 1].slots[slot].card.id != 0 &&
            func_ov002_021b3dec(side, slot, 0x17be) != 0 &&
            func_ov002_021c1d40(side, slot, 0) == 0) {
            if (func_ov002_021de4e4(side, slot, 0) == 0)
                func_ov002_021d5a90(side, slot, 0x17be, 1);
            data_ov002_022cf08c.scanIndex++;
            return 0;
        }
        data_ov002_022cf08c.scanIndex++;
    }
    return 1;
}
