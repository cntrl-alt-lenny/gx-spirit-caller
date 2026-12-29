#include "game/ov002_decision_cards.h"
#include "game/ov002_command_ids.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_queue.h"

typedef unsigned short u16;
typedef union {
    unsigned int packed;
    struct { unsigned int amount:16; unsigned int side:1; unsigned int unused:15; } bits;
} Event;
void Ov002_QueueGainLifePoints(int side, int amount) {
    int other;
    int playerBit;
    Event event;
    if (amount == 0) return;
    other = 1 - side;
    if (Ov002_CountActiveCardsOf(other, BAD_REACTION_TO_SIMOCHI, -1) != 0) {
        Ov002_QueueShowActiveCardEffects(other, BAD_REACTION_TO_SIMOCHI);
        Ov002_QueueLoseLifePointsByEffect(side, amount, 1, BAD_REACTION_TO_SIMOCHI);
        return;
    }
    if (amount > 0xffff) amount = 0xffff;
    playerBit = side != 0 ? DUEL_CMD_PLAYER_BIT : 0;
    Ov002_QueueCommand((u16)(playerBit | DUEL_CMD_GAIN_LIFE_POINTS), (u16)amount, 4, 0);
    event.bits.side = side;
    event.bits.amount = amount;
    Ov002_RecordEvent(0x11, event.packed);
    Ov002_AddCountersToActiveCardsOf(side, FIRE_PRINCESS, 1);
}
