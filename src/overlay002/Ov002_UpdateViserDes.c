#include "game/ov002_effects.h"
#include "game/ov002_counters.h"
#include "game/ov002_leave_field.h"
#include "game/ov002_queue.h"
#include "game/ov002_recheck.h"
#include "game/ov002_slot_effects.h"
#include "game/ov002_slot_stats.h"

void Ov002_UpdateViserDes(int player, int slot, int skip) {
    int target = Ov002_GetEquippedSlot(player, slot);
    int targetPlayer, targetSlot;

    if (target != NO_LINK) {
        if (Ov002_CanIncreaseSlotCounter(player, slot) != 0) {
            targetPlayer = (u8)target;
            targetSlot = (u8)((u16)target >> 8);
            Ov002_QueueIncrementOrResetSlotCounter(player, slot, 1);
            if (Ov002_GetSlotCounterBelowLimit(player, slot) + 1 >= 3) {
                Ov002_QueueRemoveSlotLinkBySource(
                        targetPlayer, targetSlot, (u16)((u8)player | ((u8)slot << 8)), 1);
                if (skip == 0) {
                    if (((SLOT(player, slot).flags >> SLOT_EFFECTS_DISABLED_BIT) & 1) == 0) {
                        Ov002_QueueCardActivation(player, slot,
                                SLOT(player, slot).card.index * 2 + SLOT(player, slot).card.player);
                        Ov002_DestroySlotBySourceId(targetPlayer, targetSlot, targetPlayer != player,
                                Ov002_GetSlotCardId(player, slot));
                    }
                }
            }
        }
    }
}
