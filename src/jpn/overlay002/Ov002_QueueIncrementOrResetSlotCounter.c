#include "game/ov002_command_ids.h"

#include "ov002_core.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_GetSlotCounterLimit(int id);
extern int Ov002_GetSlotCounterBelowLimit(int player, int slot);

/* Queues an increment or a reset. The reset is left out only if Ov002_GetSlotCounterBelowLimit
 * gives 0; it is queued when that gives -1, for example at the limit. */
void Ov002_QueueIncrementOrResetSlotCounter(int player, int slot, int increment) {
    int limit = Card_GetSlotCounterLimit(Ov002_GetSlotCardId(player, slot));

    if (limit == 0) {
        return;
    }
    if (increment != 0) {
        Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_UPDATE_COUNTER),
                (u16)slot, 1, 0);
        return;
    }
    {
        int count = Ov002_GetSlotCounterBelowLimit(player, slot);

        if (count == 0) {
            return;
        }
    }
    Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_UPDATE_COUNTER),
            (u16)slot, 0, 0);
}
