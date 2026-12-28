#include "../game/ov002_effect.h"
#include "game/ov002_command_ids.h"

#include "ov002_core.h"

int Ov002_ResolveKuriboh(Ov002Effect *self) {
    Ov002_QueueCommand((u16)((self->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CANCEL_BATTLE_DAMAGE),
            0, 0, 0);
    return 0;
}
