#include "../game/ov002_effects.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_slot_stats.h"

int Ov002_DestroyNewerDuplicateMonster(int id) {
    int pass, player, slot, otherSlot;

    for (pass = 0; pass < 2; pass++) {
        player = DUEL.turnPlayer ^ pass;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_IsCardActiveAt(player, slot, id) != 0) {
                for (otherSlot = 0; otherSlot < MONSTER_SLOTS; otherSlot++) {
                    if (otherSlot != slot && id == Ov002_GetSlotCardId(player, otherSlot) &&
                            SLOT(player, otherSlot).faceUp != 0) {
                        u32 flags = SLOT(player, otherSlot).flags;
                        if ((((flags >> 1) | (flags >> 2)) & 1) == 0) {
                            if (SLOT(player, slot).serial > SLOT(player, otherSlot).serial) {
                                Ov002_DestroySlotBySourceId(player, slot, 0, 0);
                                return 1;
                            } else {
                                Ov002_DestroySlotBySourceId(player, otherSlot, 0, 0);
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
