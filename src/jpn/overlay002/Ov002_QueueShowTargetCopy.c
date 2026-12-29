#include "game/ov002_command_ids.h"
#include "../game/ov002_display_commands.h"

#include "ov002_core.h"

void Ov002_QueueShowTargetCopy(int player, int area, int copy) {
    Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SHOW_TARGET), (u16)area,
            (u16)copy, 0);
}
