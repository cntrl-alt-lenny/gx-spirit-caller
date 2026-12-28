#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

typedef unsigned short u16;
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_TriggerDarkRoomOfNightmare(int player);
extern void Ov002_RecordEvent(int event, unsigned int details);
typedef union {
    unsigned int packed;
    struct { unsigned int amount:16; unsigned int side:1; unsigned int unused:15; } bits;
} Event;
int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card) {
    int playerBit;
    Event event;
    if (amount == 0) return 0;
    if (check != 0) {
        if (Ov002_SlotHasEffect(side, PLAYER_EFFECTS, 0x1805) != 0) return 0;
    }
    if (Ov002_SlotHasEffect(side, PLAYER_EFFECTS, 0x1850) != 0) return 0;
    if (Ov002_SlotHasEffect(side, PLAYER_EFFECTS, 0x1a06) != 0) return 0;
    if (Ov002_CountActiveCardsOf(side, 0x18c4, -1) != 0) return 0;
    if (amount > 0xffff) amount = 0xffff;
    playerBit = side != 0 ? DUEL_CMD_PLAYER_BIT : 0;
    Ov002_QueueCommand((u16)(playerBit | DUEL_CMD_LOSE_LIFE_POINTS), (u16)amount, 0, (u16)card);
    if (card != 0x159b) Ov002_TriggerDarkRoomOfNightmare(side);
    event.bits.side = side;
    event.bits.amount = amount;
    Ov002_RecordEvent(0x10, event.packed);
    return 1;
}

