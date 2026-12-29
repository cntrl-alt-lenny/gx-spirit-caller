#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_recheck.h"
#include "../game/ov002_slot_stats.h"

int Ov002_RecheckBerserkGorilla(void) {
    int player;
    int slot;
    int pass;
    char *cursor;

    for (pass = 0; pass < 2; pass++) {
        player = TURN.turnPlayer ^ pass;
        cursor = ROW_BYTES(player);
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++, cursor += sizeof(Ov002Slot)) {
            if (Ov002_IsCardActiveAt(player, slot, BERSERK_GORILLA) != 0 &&
                    CURSOR_SLOT(cursor).battlePosition != 0) {
                Ov002_DestroySlotBySourceId(player, slot, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
