#include "../game/ov002_battle.h"
#include "../game/ov002_queue.h"

/* Writes the flag at once and queues the command, unless it already has that value. */
void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled) {
    if (enabled != ((FLAGS(PLAYER_OFFSET(player), slot) >> bit) & 1)) {
        Ov002_WriteSlotFlag(player, slot, bit, enabled);
        Ov002_QueueCommand((u16)((player != 0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SET_SLOT_FLAG),
                slot, bit, enabled);
    }
}
