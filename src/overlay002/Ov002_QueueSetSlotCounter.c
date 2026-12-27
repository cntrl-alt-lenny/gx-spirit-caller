#include "game/ov002_command_ids.h"

extern void Ov002_QueueCommand(unsigned short command, unsigned short a,
                               unsigned short b, unsigned short c);

void Ov002_QueueSetSlotCounter(int player, int slot, int value) {
    unsigned char slotByte = (unsigned char)slot;
    unsigned short packed =
            (unsigned short)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SET_SLOT_COUNTER);
    Ov002_QueueCommand(
            packed, slotByte, (unsigned short)value, (unsigned short)((unsigned)value >> 16));
}
