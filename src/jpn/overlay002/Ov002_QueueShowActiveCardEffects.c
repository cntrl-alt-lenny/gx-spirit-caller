#include "game/ov002_command_ids.h"
#include "../game/ov002_display_commands.h"

#include "ov002_core.h"

void Ov002_QueueShowActiveCardEffects(int player, int cardId) {
    if (player < 0) {
        Ov002_QueueCommand(DUEL_CMD_SHOW_ACTIVE_CARD_EFFECTS, (u16)cardId, 1, 0);
        return;
    }
    Ov002_QueueCommand(
            (u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SHOW_ACTIVE_CARD_EFFECTS),
            (u16)cardId, 0, 0);
}
