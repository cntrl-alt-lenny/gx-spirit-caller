#include "../game/ov002_duel.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_slot_stats.h"

extern char gOv002_Duel_SlotCounter[];
extern int Card_GetMaxCounters(int card);

/* The slot's counter if Card_GetMaxCounters allows the card any, else 0. */
int Ov002_GetSlotSpellCounterCount(int player, int slot) {
    if (Card_GetMaxCounters(Ov002_GetSlotCardId(player, slot)) == 0) {
        return 0;
    }
    return (int)gOv002_Duel.players[player & 1].slots[slot].counter;
}
