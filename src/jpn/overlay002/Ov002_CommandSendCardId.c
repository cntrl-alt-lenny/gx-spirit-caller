#include "../game/ov002_command.h"

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);

void Ov002_CommandSendCardId(void) {
    Ov002_StartScreenCommand(54, COMMAND.a, 0, 0);
    COMMAND_QUEUE.active = 0;
}
