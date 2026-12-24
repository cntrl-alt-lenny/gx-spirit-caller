#include "../game/ov002_duel.h"

extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_QueueRemoveSlotEffect(int arg0, int arg1, int arg2, int arg3);
int func_ov002_02263e1c(u32 self, int arg) {
    while (data_ov002_022cf08c.scanIndex < 10) {
        u32 i = data_ov002_022cf08c.scanIndex;
        int player;
        int slot;
        player = self ^ (i / 5);
        slot = data_ov002_022cf08c.scanIndex % 5;
        if (data_ov002_022cf08c.players[player & 1].slots[slot].card.id != 0 &&
            Ov002_SlotHasEffect(player, slot, arg) != 0) {
            if (Ov002_DestroySlotByCardId(player, slot, 0, 0) == 0)
                Ov002_QueueRemoveSlotEffect(player, slot, arg, 1);
            data_ov002_022cf08c.scanIndex++;
            return 0;
        }
        data_ov002_022cf08c.scanIndex++;
    }
    return 1;
}
