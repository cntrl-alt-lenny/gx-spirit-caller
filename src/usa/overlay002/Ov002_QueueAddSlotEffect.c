#include "game/ov002_command_ids.h"

extern void Ov002_QueueCommand(unsigned short command, unsigned short b,
                               unsigned short c, unsigned short d);

void Ov002_QueueAddSlotEffect(
        int player, int slot, unsigned short effectKey, int kindAndParameter,
        unsigned short value) {
    Ov002_QueueCommand(
            (unsigned short)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_ADD_SLOT_EFFECT),
            (unsigned short)((slot & 0xff) | ((unsigned char)kindAndParameter << 8)),
            effectKey, value);
}
