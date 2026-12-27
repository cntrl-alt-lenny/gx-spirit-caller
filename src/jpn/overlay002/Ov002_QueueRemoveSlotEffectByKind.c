#include "game/ov002_command_ids.h"

#include "ov002_core.h"
extern int Ov002_SlotHasEffectKind(int player, int slot, int effectId, int kind);

void Ov002_QueueRemoveSlotEffectByKind(int player, int slot, int effect, int kind, int all) {
    int r = Ov002_SlotHasEffectKind(player, slot, effect, kind);
    if (r == 0) {
        return;
    }
    Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_REMOVE_SLOT_EFFECT),
            (u16)((u8)slot | ((u8)kind << 8)), (u16)effect, (u16)((u8)all | 0x100));
}
