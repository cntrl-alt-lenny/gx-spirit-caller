#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern s32 Ov002_CountSlotEffects(s32 player, s32 slot, int effectId);
extern s32 Ov002_GetSlotCardId(s32 player, s32 slot);
extern void Ov002_QueueRemoveSlotEffect(s32 player, s32 slot, int effect, int all);
extern void func_ov002_021d90f0(s32, s32, s32);

s32 Ov002_UpdateSilentMagicianLV4(void) {
    s32 player;
    s32 rowOffset;
    s32 slot;
    s32 pass;
    u32 flags;
    char *cursor;

    pass = 0;
nextPlayer:
    slot = 0;
    player = (TURN.turnPlayer) ^ pass;
    rowOffset = PLAYER_OFFSET(player);
    cursor = (char *)&DUEL + rowOffset;
nextSlot:
    if ((Ov002_GetSlotCardId(player, slot) == SILENT_MAGICIAN_LV4) &&
            ((CURSOR_SLOT(cursor).faceUp) != 0)) {
        flags = (u32)(CURSOR_SLOT(cursor).flags);
        if (!(((flags >> 1) | (flags >> 2)) & 1) &&
                (Ov002_CountSlotEffects(player, slot, SILENT_MAGICIAN_LV4) != 0)) {
            if (!(((u32) * (int *)((slot * sizeof(Ov002Slot)) +
                                   (data_ov002_022cf0cc + rowOffset)) >>
                          6) &
                        1)) {
                func_ov002_021d90f0(
                        player, slot, Ov002_CountSlotEffects(player, slot, SILENT_MAGICIAN_LV4));
            }
            Ov002_QueueRemoveSlotEffect(player, slot, SILENT_MAGICIAN_LV4, 1);
            return 1;
        }
    }
    slot += 1;
    cursor += sizeof(Ov002Slot);
    if (slot > 4) {
        pass += 1;
        if (pass >= 2) {
            return 0;
        }
        goto nextPlayer;
    }
    goto nextSlot;
}
