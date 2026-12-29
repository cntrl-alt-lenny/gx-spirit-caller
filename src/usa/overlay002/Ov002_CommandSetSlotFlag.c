#include "../game/ov002_command.h"

#include "../game/ov002_screen_command.h"

void Ov002_CommandSetSlotFlag(void) {
    int player = COMMAND_PLAYER;

    Ov002_WriteSlotFlag(player, COMMAND.a, COMMAND.b, COMMAND.c);
    Ov002_StartScreenCommand(0x24, 0, 0, 0);
    COMMAND_QUEUE.active = 0;
}
