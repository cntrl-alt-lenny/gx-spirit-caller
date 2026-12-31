#include "../game/ov002_player_fields.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_duel.h"

/* Ov002_GetUncappedSlotCounterCount: sibling of Ov002_GetSlotSpellCounterCount with the Card_HasUncappedCounters
 * gate. */
extern int Card_HasUncappedCounters(int a);
int Ov002_GetUncappedSlotCounterCount(int player, int slot) {
    if (Card_HasUncappedCounters(Ov002_GetSlotCardId(player, slot)) == 0) {
        return 0;
    }
    return gOv002_Duel.players[player & 1].slots[slot].counter;
}
