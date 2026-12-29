#include "game/ov002_command_ids.h"
#include "../game/ov002_queue.h"

void Ov002_QueueSetSlotCounter(int player, int slot, int value) {
    unsigned char slotByte = (unsigned char)slot;
    unsigned short packed =
            (unsigned short)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SET_SLOT_COUNTER);
    Ov002_QueueCommand(
            packed, slotByte, (unsigned short)value, (unsigned short)((unsigned)value >> 16));
}
