#include "game/ov002_command_ids.h"

extern int data_ov002_022cf1ac[];
extern void Ov002_WriteSlotFlag(int a, int b, int c, int d);
extern void Ov002_QueueCommand(
        unsigned short command, unsigned short b, unsigned short c, unsigned short d);

void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled) {
    if (enabled !=
            ((*(unsigned int *)((char *)data_ov002_022cf1ac + (player & 1) * 0x868 + slot * 20) >>
                     bit) &
                    1)) {
        Ov002_WriteSlotFlag(player, slot, bit, enabled);
        Ov002_QueueCommand(
                (unsigned short)((player != 0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SET_SLOT_FLAG),
                slot, bit, enabled);
    }
}
