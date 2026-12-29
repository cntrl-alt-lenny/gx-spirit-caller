#include "game/ov002_command_ids.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_stats.h"

#include "../game/ov002_duel.h"

extern int Card_HasUncappedCounters(int x);

void Ov002_QueueChangeUncappedCounters(int player, int slot, int change)
{
    int v;

    if (Card_HasUncappedCounters(Ov002_GetSlotCardId(player, slot)) == 0) {
        return;
    }
    v = gOv002_Duel.players[player & 1].slots[slot].counter;
    if (change > 0) {
        Ov002_QueueCommand((player != 0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CHANGE_COUNTERS, slot,
                (short)change, 1);
    } else if (v > 0) {
        Ov002_QueueCommand((player != 0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CHANGE_COUNTERS, slot,
                (short)change, 1);
    }
}
