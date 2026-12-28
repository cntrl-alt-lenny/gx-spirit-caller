#include "game/ov002_command_ids.h"
#include "../game/ov002_effects.h"

extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);

/* Removes the link from the source to the slot; source has the player in the low byte and the slot
 * in the high byte. */
void Ov002_QueueRemoveSlotEffectByPair(int player, int slot, int source, int all) {
    u16 packed = (u16)source;

    if (Ov002_GetSlotLinkKind(player, slot, source & 0xff, (packed >> 8) & 0xff) == 0) {
        return;
    }
    Ov002_QueueCommand((u16)((player != 0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_REMOVE_SLOT_EFFECT),
            (u16)((slot & 0xff) | (FIRST_ATTACHMENT_KIND << 8)), (u16)source, (u16)all);
}
