#include "../game/ov002_duel.h"

extern int func_ov002_021b3538(int player, int idx);
extern int Ov002_CanIncreaseSlotCounter(int arg0, int arg1);
extern void func_ov002_021d9054(int arg0, int arg1, int arg2);
extern int Ov002_GetSlotCounterBelowLimit(int player, int idx);
extern void Ov002_QueueRemoveSlotEffectByPair(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_QueueCardActivation(int arg0, int arg1, int idx);
extern int Ov002_GetSlotCardId(int a, int b);
extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);
void func_ov002_022559e0(int player, int slot, int flag)
{
    int pair = func_ov002_021b3538(player, slot);
    int lo, hi;
    if (pair != 0xffff) {
        if (Ov002_CanIncreaseSlotCounter(player, slot) != 0) {
            lo = (u8)pair;
            hi = (u8)((u16)pair >> 8);
            func_ov002_021d9054(player, slot, 1);
            if (Ov002_GetSlotCounterBelowLimit(player, slot) + 1 >= 3) {
                Ov002_QueueRemoveSlotEffectByPair(lo, hi, (u16)((u8)player | ((u8)slot << 8)), 1);
                if (flag == 0) {
                    if (((data_ov002_022cf08c.players[player & 1].slots[slot].flags >> 6) & 1) == 0) {
                        Ov002_QueueCardActivation(player, slot, data_ov002_022cf08c.players[player & 1].slots[slot].card.index * 2 + data_ov002_022cf08c.players[player & 1].slots[slot].card.player);
                        Ov002_DestroySlotByCardId(lo, hi, lo != player, Ov002_GetSlotCardId(player, slot));
                    }
                }
            }
        }
    }
}
