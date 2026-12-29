#include "../game/ov002_command.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_screen.h"

#include "../game/ov002_screen_command.h"

void Ov002_CommandShowDestinyBoardLetter(void) {
    int player = COMMAND_PLAYER;
    int step = COMMAND_QUEUE.step;
    u16 ordinal = COMMAND.a;
    u16 slot = COMMAND.b;

    if (step == 0) {
        Ov002_StartScreenCommand(0x3b, player, slot, ordinal);
        COMMAND_QUEUE.step++;
    } else {
        if (Ov002_IsScreenCommandBusy(0x3b) == 0) {
            COMMAND_QUEUE.active = 0;
        }
    }
}
