#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_recheck.h"
#include "../game/ov002_slot_stats.h"

int Ov002_RecheckReaperDestruction(void) {
    int player, slot, pass;
    char *base, *cursor;

    if ((TURN.flags & 1) && TURN.battleStep < 9) {
        return 0;
    }
    for (pass = 0; pass < 2; pass++) {
        player = TURN.turnPlayer ^ pass;
        base = ROW_BYTES(player);
        cursor = base;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++, cursor += sizeof(Ov002Slot)) {
            int id = Ov002_GetSlotCardId(player, slot);
            if (id == SPIRIT_REAPER || id == 0x1598) {
                u32 flags = CURSOR_SLOT(cursor).flags;
                if (CURSOR_SLOT(cursor).faceUp & ~((flags >> 6) & 1) &
                        ~(((flags >> 1) | (flags >> 2)) & 1)) {
                    if (Ov002_FindSlotNodeWhere(player, slot, Ov002_IsReaperTargetingNode, 0)) {
                        Ov002_DestroySlotBySourceId(player, slot, 0, 0);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
