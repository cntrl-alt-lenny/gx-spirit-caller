#include "../game/ov002_effects.h"

extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_CanIncreaseSlotCounter(int player, int slot);
extern void Ov002_QueueIncrementOrResetSlotCounter(int player, int slot, int increment);
extern int Ov002_GetSlotCounterBelowLimit(int player, int slot);
extern void Ov002_QueueRemoveSlotEffectByPair(int player, int slot, int source, int all);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);

void Ov002_UpdateViserDes(int player, int slot, int skip) {
    int target = Ov002_GetEquippedSlot(player, slot);
    int targetPlayer, targetSlot;

    if (target != NO_LINK) {
        if (Ov002_CanIncreaseSlotCounter(player, slot) != 0) {
            targetPlayer = (u8)target;
            targetSlot = (u8)((u16)target >> 8);
            Ov002_QueueIncrementOrResetSlotCounter(player, slot, 1);
            if (Ov002_GetSlotCounterBelowLimit(player, slot) + 1 >= 3) {
                Ov002_QueueRemoveSlotEffectByPair(
                        targetPlayer, targetSlot, (u16)((u8)player | ((u8)slot << 8)), 1);
                if (skip == 0) {
                    if (((SLOT(player, slot).flags >> 6) & 1) == 0) {
                        Ov002_QueueCardActivation(player, slot,
                                SLOT(player, slot).card.index * 2 + SLOT(player, slot).card.player);
                        Ov002_DestroySlotByCardId(targetPlayer, targetSlot, targetPlayer != player,
                                Ov002_GetSlotCardId(player, slot));
                    }
                }
            }
        }
    }
}
