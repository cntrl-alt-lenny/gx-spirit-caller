#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"
#include "../game/ov002_display_commands.h"

#include "../game/ov002_duel.h"
#include "ov002_core.h"

void Ov002_QueueShowTargetAtDeckTop(int player) {
    int flag = player ? DUEL_CMD_PLAYER_BIT : 0;
    Ov002Player *row = &gOv002_Duel.players[player & 1];
    Ov002_QueueCommand((u16)(flag | DUEL_CMD_SHOW_TARGET), DECK,
            (u16)(row->deck[0].index * 2 + row->deck[0].player), 0);
}
