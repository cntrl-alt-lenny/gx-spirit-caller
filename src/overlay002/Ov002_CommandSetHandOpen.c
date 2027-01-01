#include "game/ov002_player_fields.h"
#include "game/ov002_areas.h"
#include "game/ov002_command.h"
#include "game/ov002_screen.h"

#include "game/ov002_screen_command.h"

void Ov002_CommandSetHandOpen(void) {
    int player = COMMAND_PLAYER;
    int open = COMMAND.a;

    switch (COMMAND_QUEUE.step) {
    case 0:
        Ov002_SetPlayerFlag(player, PLAYER_HAND_OPEN_BIT, open);
        Ov002_StartScreenCommand(SCREEN_REVEAL_HAND, player, open, 0);
        if (open != 0) {
            gOv002_Duel.players[player & 1].slots[PLAYER_EFFECTS].flags |= PLAYER_HAND_SHOWN;
        }
        COMMAND_QUEUE.step += 1;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(SCREEN_REVEAL_HAND) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
