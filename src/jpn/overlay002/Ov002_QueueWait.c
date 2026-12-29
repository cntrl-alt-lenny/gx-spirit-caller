#include "game/ov002_command_ids.h"
#include "../game/ov002_display_commands.h"

#include "ov002_core.h"

void Ov002_QueueWait(int threshold) {
    Ov002_QueueCommand(DUEL_CMD_WAIT, (u16)threshold, 0, 0);
}
