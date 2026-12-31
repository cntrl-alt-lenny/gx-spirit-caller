#include "../game/ov002_turn_view.h"
#include "game/ov002_command_ids.h"
#include "../game/ov002_duel.h"

#include "ov002_core.h"

void Ov002_QueueSetDuelFlag(int bit, int val)
{
    if (val == (((unsigned)data_ov002_022d008c.flags >> bit) & 1)) {
        return;
    }
    Ov002_SetDuelFlag(bit, val);
    Ov002_QueueCommand(DUEL_CMD_SET_DUEL_FLAG, (unsigned short)bit, (unsigned short)val, 0);
}
