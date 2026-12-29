#include "../game/ov002_command.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_screen.h"

#include "../game/ov002_screen_command.h"

void Ov002_CommandShowDieRoll(void) {
    int player = COMMAND_PLAYER;
    int source = COMMAND.a;
    int roll = COMMAND.b;

    if (COMMAND_QUEUE.step == 0) {
        Ov002_NextDuelRandom15();
        Ov002_StartScreenCommand(0x38, player, source, roll);
        COMMAND_QUEUE.step++;
    } else {
        if (Ov002_IsScreenCommandBusy(0x38) == 0) {
            COMMAND_QUEUE.active = 0;
        }
    }
}
