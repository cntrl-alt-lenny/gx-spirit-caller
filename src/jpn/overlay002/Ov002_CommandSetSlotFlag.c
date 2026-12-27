#include "../game/ov002_command.h"

extern void Ov002_WriteSlotFlag(int player, int slot, int bit, int enabled);

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);

void Ov002_CommandSetSlotFlag(void) {
    int player = COMMAND_PLAYER;

    Ov002_WriteSlotFlag(player, COMMAND.a, COMMAND.b, COMMAND.c);
    Ov002_StartScreenCommand(0x24, 0, 0, 0);
    COMMAND_QUEUE.active = 0;
}
