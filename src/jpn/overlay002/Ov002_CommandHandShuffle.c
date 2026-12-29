#include "../game/ov002_player_fields.h"
#include "game/ov002_areas.h"
#include "../game/ov002_command.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_screen.h"

#include "../game/ov002_screen_command.h"

void Ov002_CommandHandShuffle(void) {
    int player = COMMAND_PLAYER;
    u32 seed = COMMAND.a | (COMMAND.b << 16);

    switch (COMMAND_QUEUE.step) {
    case 0:
        if (Ov002_IsScreenCommandBusy(-1) != 0) {
            return;
        }
        DUEL.randomSeed = seed;
        if (Ov002_ShuffleClosedHand(player) != 0) {
            Ov002_StartScreenCommand(0x10, player, 0, 0);
        }
        gOv002_Duel.players[player & 1].slots[PLAYER_EFFECTS].flags &= ~4;
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x10) != 0) {
            return;
        }
        COMMAND_QUEUE.active = 0;
        return;
    default:
        break;
    }
}
