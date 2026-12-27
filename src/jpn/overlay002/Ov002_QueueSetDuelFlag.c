#include "game/ov002_command_ids.h"

#include "ov002_core.h"

extern void Ov002_SetDuelFlag(int bit, int set);

void Ov002_QueueSetDuelFlag(int bit, int val)
{
    if (val == (((unsigned)D016C->f_d0 >> bit) & 1))
        return;
    Ov002_SetDuelFlag(bit, val);
    Ov002_QueueCommand(DUEL_CMD_SET_DUEL_FLAG, (unsigned short)bit, (unsigned short)val, 0);
}
