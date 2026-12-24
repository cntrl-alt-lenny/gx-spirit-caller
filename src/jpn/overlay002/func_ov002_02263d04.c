#include "../game/ov002_duel.h"

extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern int func_ov002_021de850(int p, int slot, int q, u16 val);
extern void Ov002_QueueRemoveSlotEffect(int arg0, int arg1, int arg2, int arg3);
int func_ov002_02263d04(u32 self, u16 arg) {
    while (data_ov002_022cf08c.scanIndex < 10) {
        u32 i = data_ov002_022cf08c.scanIndex;
        int player;
        int slot;
        player = self ^ (i / 5);
        slot = data_ov002_022cf08c.scanIndex % 5;
        if (data_ov002_022cf08c.players[player & 1].slots[slot].card.id != 0 &&
            Ov002_SlotHasEffect(player, slot, arg) != 0) {
            if (func_ov002_021de850(player, slot, 0, arg) == 0)
                Ov002_QueueRemoveSlotEffect(player, slot, arg, 1);
            data_ov002_022cf08c.scanIndex++;
            return 0;
        }
        data_ov002_022cf08c.scanIndex++;
    }
    return 1;
}
