#include "../game/ov002_command.h"
#include "../game/ov002_display_commands.h"

#include "../game/ov002_screen_command.h"

void Ov002_CommandShowAttackSelection(void) {
    int attacker = COMMAND_PLAYER;

    Ov002_StartScreenCommand(9, attacker, 0, 0);
    Ov002_StartScreenCommand(0x24, 0, 0, 0);
    COMMAND_QUEUE.active = 0;
}
