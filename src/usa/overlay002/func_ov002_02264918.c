#include "../game/ov002_duel.h"

extern int func_ov002_021babc8(int a0, int a1, int a2);
extern int func_ov002_021b9dec(int a0, int a1);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
int func_ov002_02264918(u32 self) {
    u32 i = data_ov002_022cf08c.scanIndex;
    while (i < 10) {
        int side = self ^ (i / 5);
        int slot = i % 5 + 5;
        if (func_ov002_021babc8(side, slot, 0x17f8) != 0) {
            Ov002Slot *entry = &data_ov002_022cf08c.players[side & 1].slots[slot];
            int id = func_ov002_021b9dec(side, slot);
            u32 packed = ((side << 31) & 0x80000000) | 0x0a000000 | (((side ^ self) << 24) & 0x01000000) | 0x200000 | ((slot << 16) & 0x1f0000) ;
            func_ov002_021e2fc4(packed | (u16)id,
                              (u16)(entry->card.index * 2 + entry->card.player), 0);
            data_ov002_022cf08c.scanIndex++;
            return 0;
        }
        i = data_ov002_022cf08c.scanIndex + 1;
        data_ov002_022cf08c.scanIndex = i;
    }
    return 1;
}
