#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_recheck.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

int Ov002_RecheckGradiusOption(void) {
    int pass, player, slot;

    for (pass = 0; pass < 2; pass++) {
        player = DUEL.turnPlayer ^ pass;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_IsCardActiveAt(player, slot, GRADIUS_OPTION) != 0) {
                int target = Ov002_GetEquippedSlot(player, slot);
                if (target != NO_LINK) {
                    if (DUEL.players[(u8)target & 1].slots[(u8)((u16)target >> 8)].card.id != 0 &&
                            DUEL.players[(u8)target & 1].slots[(u8)((u16)target >> 8)].faceUp ==
                                    0) {
                        Ov002_DestroySlotBySourceId(player, slot, 0, 0);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
