#include "../game/ov002_player_fields.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_slot_stats.h"

extern int Card_GetSlotCounterLimit(int id);

/* Whether Ov002_GetSlotCounterBelowLimit accepts the card in the slot (the link, effect or row it may
 * need is there) and its counter is below the card's limit. */
int Ov002_CanIncreaseSlotCounter(int player, int slot) {
    int limit = Card_GetSlotCounterLimit(Ov002_GetSlotCardId(player, slot));

    if (limit != 0 && Ov002_GetSlotCounterBelowLimit(player, slot) >= 0) {
        return limit > (u16)gOv002_Duel.players[player & 1].slots[slot].counter;
    }
    return 0;
}
