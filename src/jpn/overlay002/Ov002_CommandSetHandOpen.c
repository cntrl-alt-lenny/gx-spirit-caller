#include "../game/ov002_player_fields.h"
#include "game/ov002_areas.h"
#include "../game/ov002_command.h"
#include "../game/ov002_screen.h"

#include "../game/ov002_screen_command.h"

void Ov002_CommandSetHandOpen(void) {
    int player = COMMAND_PLAYER;
    int open = COMMAND.a;

    switch (COMMAND_QUEUE.step) {
    case 0:
        Ov002_SetPlayerFlag(player, 1, open);
        Ov002_StartScreenCommand(0x12, player, open, 0);
        if (open != 0) {
            gOv002_Duel.players[player & 1].slots[PLAYER_EFFECTS].flags |= 4;
        }
        COMMAND_QUEUE.step += 1;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x12) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
