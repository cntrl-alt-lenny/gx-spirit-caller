#include "game/ov002_command_ids.h"
#include "../game/ov002_display_commands.h"

#include "ov002_core.h"

/* Show the area with no copy or ordinal supplied. */
void Ov002_QueueShowTargetSlot(int player, int area) {
    Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SHOW_TARGET),
            (u16)area, 0, 0);
}
