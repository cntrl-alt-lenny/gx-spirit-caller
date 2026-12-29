#include "../game/ov002_command.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_screen.h"

#include "../game/ov002_screen_command.h"

/* Screen 0x42 receives the side comparison but has no handler in EUR. */
void Ov002_CommandSendChainSide(void) {
    int player = COMMAND_PLAYER;
    int sideFlag = COMMAND.a;

    if (COMMAND_QUEUE.step == 0) {
        Ov002_StartScreenCommand(0x42, player, sideFlag, 0);
        COMMAND_QUEUE.step = COMMAND_QUEUE.step + 1;
        return;
    }
    if (Ov002_IsScreenCommandBusy(0x42) == 0) {
        COMMAND_QUEUE.active = 0;
    }
}
