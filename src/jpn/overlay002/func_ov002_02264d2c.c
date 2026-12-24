#include "../game/ov002_duel.h"

extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern void Ov002_QueueRemoveSlotEffect(int arg0, int arg1, int arg2, int arg3);
int func_ov002_02264d2c(u32 a) {
    while (data_ov002_022cf08c.scanIndex < 10) {
        u32 i = data_ov002_022cf08c.scanIndex;
        int side;
        int slot;
        side = a ^ (i / 5);
        slot = data_ov002_022cf08c.scanIndex % 5;
        if (data_ov002_022cf08c.players[side & 1].slots[slot].card.id != 0 &&
            Ov002_SlotHasEffect(side, slot, 0x1a74) != 0) {
            Ov002_QueueRemoveSlotEffect(side, slot, 0x1a74, 1);
            Ov002_QueueRemoveSlotEffect(side, slot, 0x1419, 1);
            data_ov002_022cf08c.scanIndex++;
            return 0;
        }
        data_ov002_022cf08c.scanIndex++;
    }
    return 1;
}
