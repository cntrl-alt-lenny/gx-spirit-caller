#include "game/ov002_command_ids.h"

typedef unsigned short u16;
extern void Ov002_QueueCommand(u16 command, u16 b, u16 c, u16 d);

void Ov002_QueueSetSlotCounterByAddition(int player, int slot, unsigned int amount) {
    int playerBit = (player != 0) ? DUEL_CMD_PLAYER_BIT : 0;
    Ov002_QueueCommand((u16)(playerBit | DUEL_CMD_SET_SLOT_COUNTER), (u16)((slot & 0xFF) | 0x100),
            (u16)amount, (u16)(amount >> 16));
}
