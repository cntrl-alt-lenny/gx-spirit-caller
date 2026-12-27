#include "../game/ov002_command.h"

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);

void Ov002_CommandSetSlotCounter(void) {
    int player = COMMAND_PLAYER;
    int target = COMMAND.a;
    int low = COMMAND.b;
    int high = COMMAND.c;
    int slot = (unsigned char)target;
    int add = (unsigned char)(target >> 8);
    unsigned int value = low | (high << 16);

    if (add) {
        SLOT(player, slot).counter += value;
    } else {
        SLOT(player, slot).counter = value;
    }
    Ov002_StartScreenCommand(0x24, 0, 0, 0);
    COMMAND_QUEUE.active = 0;
}
