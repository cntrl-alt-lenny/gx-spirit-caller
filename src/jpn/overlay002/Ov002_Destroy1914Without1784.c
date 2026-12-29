#include "../game/ov002_effects.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_slot_stats.h"

int Ov002_Destroy1914Without1784(void) {
    int player, slot, pass;

    for (pass = 0; pass < 2; pass++) {
        player = DUEL.turnPlayer ^ pass;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_IsCardActiveAt(player, slot, 0x1914) != 0 &&
                    Ov002_CountFaceUpSlotMatches(0, 0x1784) == 0 &&
                    Ov002_CountFaceUpSlotMatches(1, 0x1784) == 0) {
                Ov002_DestroySlotBySourceId(player, slot, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
