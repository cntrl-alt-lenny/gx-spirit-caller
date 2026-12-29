#include "game/ov002_command_ids.h"
#include "../game/ov002_display_commands.h"

#include "ov002_core.h"

void Ov002_QueueSendCardId(int player, int cardId) {
    Ov002_QueueCommand(
            (u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SEND_CARD_ID), (u16)cardId, 1, 0);
}
