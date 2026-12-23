#include "game/ov002_duel.h"

extern int func_ov002_021b3ecc(int arg0, int arg1, int arg2);
extern void func_ov002_021d5b80(int arg0, int arg1, int arg2, int arg3);
int func_ov002_02264e14(u32 a) {
    while (data_ov002_022cf16c.scanIndex < 10) {
        u32 i = data_ov002_022cf16c.scanIndex;
        int side;
        int slot;
        side = a ^ (i / 5);
        slot = data_ov002_022cf16c.scanIndex % 5;
        if (data_ov002_022cf16c.players[side & 1].slots[slot].card.id != 0 &&
            func_ov002_021b3ecc(side, slot, 0x1a74) != 0) {
            func_ov002_021d5b80(side, slot, 0x1a74, 1);
            func_ov002_021d5b80(side, slot, 0x1419, 1);
            data_ov002_022cf16c.scanIndex++;
            return 0;
        }
        data_ov002_022cf16c.scanIndex++;
    }
    return 1;
}
