#include "../game/ov002_duel.h"

extern int func_ov002_021b3dec(int arg0, int arg1, int arg2);
extern void func_ov002_021d5a90(int arg0, int arg1, int arg2, int arg3);
int func_ov002_02264d2c(u32 a) {
    while (data_ov002_022cf08c.scanIndex < 10) {
        u32 i = data_ov002_022cf08c.scanIndex;
        int side;
        int slot;
        side = a ^ (i / 5);
        slot = data_ov002_022cf08c.scanIndex % 5;
        if (data_ov002_022cf08c.players[side & 1].slots[slot].card.id != 0 &&
            func_ov002_021b3dec(side, slot, 0x1a74) != 0) {
            func_ov002_021d5a90(side, slot, 0x1a74, 1);
            func_ov002_021d5a90(side, slot, 0x1419, 1);
            data_ov002_022cf08c.scanIndex++;
            return 0;
        }
        data_ov002_022cf08c.scanIndex++;
    }
    return 1;
}
