#include "../game/ov002_command.h"
#include "../game/ov002_battle.h"

#include "../game/ov002_screen_command.h"

void Ov002_CommandCancelBattleDamage(void) {
    int player = COMMAND_PLAYER;
    int i;

    for (i = 0; i < 2; i++) {
        if (player == BATTLE.damage[i].target) {
            gOv002_BattleDamage[i].amount = 0;
            break;
        }
    }
    Ov002_StartScreenCommand(15, 0, 0, 0);
    COMMAND_QUEUE.active = 0;
}
