#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

#include "ov002_core.h"

void Ov002_QueueRemoveFromPlayByDeckCopy(int player, int copy, int flags) {
    Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_REMOVE_FROM_PLAY), DECK,
            (u16)flags, (u16)copy);
}
