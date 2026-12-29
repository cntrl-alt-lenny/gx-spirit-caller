#include "../game/ov002_player_fields.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_slot_stats.h"

extern int Card_GetSpellCounterLimit(int card);

/* The slot's counter if Card_GetSpellCounterLimit allows the card any, else 0. */
int Ov002_GetSlotSpellCounterCount(int player, int slot) {
    if (Card_GetSpellCounterLimit(Ov002_GetSlotCardId(player, slot)) == 0) {
        return 0;
    }
    return (int)gOv002_Duel.players[player & 1].slots[slot].counter;
}
