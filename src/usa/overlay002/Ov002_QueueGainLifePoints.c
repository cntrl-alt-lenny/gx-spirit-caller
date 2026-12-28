#include "game/ov002_command_ids.h"

typedef unsigned short u16;
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern void Ov002_QueueShowActiveCardEffects(int player, int cardId);
extern int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_RecordEvent(int event, unsigned int details);
extern void Ov002_AddCountersToActiveCardsOf(int player, int cardId, int amount);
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
    if (Ov002_CountActiveCardsOf(other, 0x1256, -1) != 0) {
        Ov002_QueueShowActiveCardEffects(other, 0x1256);
        Ov002_QueueLoseLifePointsByEffect(side, amount, 1, 0x1256);
        return;
    }
    if (amount > 0xffff) amount = 0xffff;
    playerBit = side != 0 ? DUEL_CMD_PLAYER_BIT : 0;
    Ov002_QueueCommand((u16)(playerBit | DUEL_CMD_GAIN_LIFE_POINTS), (u16)amount, 4, 0);
    event.bits.side = side;
    event.bits.amount = amount;
    Ov002_RecordEvent(0x11, event.packed);
    Ov002_AddCountersToActiveCardsOf(side, 0x144d, 1);
}
