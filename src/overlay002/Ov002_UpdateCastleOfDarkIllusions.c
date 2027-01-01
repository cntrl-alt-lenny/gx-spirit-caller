#include "game/ov002_effects.h"
#include "game/ov002_counters.h"
#include "game/ov002_queue.h"
#include "game/ov002_recheck.h"
#include "game/ov002_slot_stats.h"

enum { TYPE_ZOMBIE = 2 };

extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);

/* In the Standby Phase, up to four times: counts the turn, then links the castle once more to every
 * face-up Zombie (flag bits 1 and 2 clear) that already has a link to it. Without flag 5 the castle
 * does nothing. With skip or flag 6 only the turn counts. */
void Ov002_UpdateCastleOfDarkIllusions(int player, int slot, int skip) {
    u16 source;
    int side, targetSlot;

    if (((SLOT(player, slot).flags >> 5) & 1) == 0) {
        return;
    }
    if (Ov002_GetSlotCounterBelowLimit(player, slot) >= 4) {
        return;
    }
    Ov002_QueueIncrementOrResetSlotCounter(player, slot, 1);
    if (skip != 0) {
        return;
    }
    if (((SLOT(player, slot).flags >> SLOT_EFFECTS_DISABLED_BIT) & 1) != 0) {
        return;
    }
    Ov002_QueueCardActivation(player, slot, COPY(SLOT(player, slot).card));
    source = (u8)player | ((u8)slot << 8);
    for (side = 0; side < 2; side++) {
        for (targetSlot = 0; targetSlot < MONSTER_SLOTS; targetSlot++) {
            if (SLOT(side, targetSlot).card.id != 0 && SLOT(side, targetSlot).faceUp != 0 &&
                    (((SLOT(side, targetSlot).flags >> 1) | (SLOT(side, targetSlot).flags >> 2)) &
                            1) == 0 &&
                    Ov002_GetSlotType(side, targetSlot) == TYPE_ZOMBIE &&
                    Ov002_GetSlotLinkKind(side, targetSlot, player, slot) != 0) {
                Ov002_QueueAddSlotEffect(side, targetSlot, source, 7, 0);
            }
        }
    }
}
