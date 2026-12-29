#include "game/ov002_effect_cards.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_tables.h"

int Ov002_StandbyBottomlessShiftingSand(int player) {
    int slot;
    if (gOv002_Duel.players[player & 1].handCount <= 4) {
        for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++) {
            if (Ov002_IsCardActiveAt(player, slot, BOTTOMLESS_SHIFTING_SAND) != 0) {
                Ov002_DestroySlotBySourceId(player, slot, 0, 0);
                return 0;
            }
        }
    }
    return 1;
}
