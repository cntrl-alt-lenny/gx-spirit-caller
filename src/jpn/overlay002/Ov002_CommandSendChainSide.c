#include "../game/ov002_command.h"

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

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
