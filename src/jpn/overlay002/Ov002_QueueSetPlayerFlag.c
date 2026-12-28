#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

extern void Ov002_SetPlayerFlag(int player, int bit, int enabled);
extern void Ov002_QueueCommand(
        unsigned short command, unsigned short b, unsigned short c, unsigned short d);

void Ov002_QueueSetPlayerFlag(int player, int bit, int enabled) {
    if (enabled != ((gOv002_Duel.players[player & 1].slots[PLAYER_EFFECTS].flags >> bit) &
            1)) {
        Ov002_SetPlayerFlag(player, bit, enabled);
        Ov002_QueueCommand((unsigned short)((player != 0 ? DUEL_CMD_PLAYER_BIT : 0) |
                                            DUEL_CMD_SET_PLAYER_FLAG),
                bit, enabled, 0);
    }
}
