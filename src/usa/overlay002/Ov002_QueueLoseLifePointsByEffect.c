#include "game/ov002_ai_cards.h"
#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

typedef unsigned short u16;
typedef union {
    unsigned int packed;
    struct { unsigned int amount:16; unsigned int side:1; unsigned int unused:15; } bits;
} Event;
int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card) {
    int playerBit;
    Event event;
    if (amount == 0) return 0;
    if (check != 0) {
        if (Ov002_SlotHasEffect(side, PLAYER_EFFECTS, HALLOWED_LIFE_BARRIER) != 0) return 0;
    }
    if (Ov002_SlotHasEffect(side, PLAYER_EFFECTS, PIKERU_S_CIRCLE_OF_ENCHANTMENT) != 0) return 0;
    if (Ov002_SlotHasEffect(side, PLAYER_EFFECTS, 0x1a06) != 0) return 0;
    if (Ov002_CountActiveCardsOf(side, 0x18c4, -1) != 0) return 0;
    if (amount > 0xffff) amount = 0xffff;
    playerBit = side != 0 ? DUEL_CMD_PLAYER_BIT : 0;
    Ov002_QueueCommand((u16)(playerBit | DUEL_CMD_LOSE_LIFE_POINTS), (u16)amount, 0, (u16)card);
    if (card != DARK_ROOM_OF_NIGHTMARE) Ov002_TriggerDarkRoomOfNightmare(side);
    event.bits.side = side;
    event.bits.amount = amount;
    Ov002_RecordEvent(0x10, event.packed);
    return 1;
}

