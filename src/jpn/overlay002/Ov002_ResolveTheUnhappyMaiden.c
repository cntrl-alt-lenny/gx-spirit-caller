#include "../game/ov002_effect.h"
#include "game/ov002_command_ids.h"
#include "../game/ov002_resolve.h"

#include "ov002_core.h"

int Ov002_ResolveTheUnhappyMaiden(Ov002Effect *self) {
    Ov002_QueueCommand((u16)((self->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_END_BATTLE_PHASE), 1,
            0, 0);
    return 0;
}
