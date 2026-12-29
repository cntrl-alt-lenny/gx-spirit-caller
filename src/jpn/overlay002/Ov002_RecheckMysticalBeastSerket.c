#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_recheck.h"
#include "../game/ov002_slot_stats.h"

s32 Ov002_RecheckMysticalBeastSerket(void) {
    s32 player;
    s32 slot;
    s32 pass;

    for (pass = 0; pass < 2; pass++) {
        player = DUEL.turnPlayer ^ pass;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_IsCardActiveAt(player, slot, MYSTICAL_BEAST_SERKET) != 0 &&
                    Ov002_CountFaceUpCardsOf(player, CATHEDRAL_OF_NOBLES) == 0) {
                Ov002_DestroySlotBySourceId(player, slot, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
