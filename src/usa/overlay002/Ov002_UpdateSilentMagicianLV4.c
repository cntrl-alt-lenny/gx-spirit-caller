#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_recheck.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

s32 Ov002_UpdateSilentMagicianLV4(void) {
    s32 player;
    s32 rowOffset;
    s32 slot;
    s32 pass;
    u32 flags;
    char *cursor;

    for (pass = 0; pass < 2; pass++) {
        player = TURN.turnPlayer ^ pass;
        rowOffset = PLAYER_OFFSET(player);
        cursor = (char *)&DUEL + rowOffset;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++, cursor += sizeof(Ov002Slot)) {
            if ((Ov002_GetSlotCardId(player, slot) == SILENT_MAGICIAN_LV4) &&
                    ((CURSOR_SLOT(cursor).faceUp) != 0)) {
                flags = (u32)(CURSOR_SLOT(cursor).flags);
                if (!(((flags >> 1) | (flags >> 2)) & 1) &&
                        (Ov002_CountSlotEffects(player, slot, SILENT_MAGICIAN_LV4) != 0)) {
                    if (!((FLAGS(rowOffset, slot) >> 6) & 1)) {
                        Ov002_QueueChangeCappedCounters(
                                player, slot, Ov002_CountSlotEffects(player, slot, SILENT_MAGICIAN_LV4));
                    }
                    Ov002_QueueRemoveSlotEffect(player, slot, SILENT_MAGICIAN_LV4, 1);
                    return 1;
                }
            }
        }
    }
    return 0;
}
